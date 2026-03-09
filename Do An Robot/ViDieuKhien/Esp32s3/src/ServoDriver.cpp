#include "ServoDriver.h"
#include "ServoConfig.h"
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// ==========================================
// SERVO DRIVER - Motion Controller
// ==========================================
// Điều khiển 17 servo qua 2 module PCA9685 trên 2 bus I2C riêng biệt.
// Tính toán motion profile mượt với cosine easing.

// ==========================================
// PCA9685 DRIVER INSTANCES
// ==========================================
static Adafruit_PWMServoDriver* pca1 = nullptr;  // Bus Wire (I2C #1)
static Adafruit_PWMServoDriver* pca2 = nullptr;  // Bus Wire1 (I2C #2)

// ==========================================
// SERVO STATE - Trạng thái từng servo
// ==========================================
struct ServoState {
    // Vị trí
    float currentAngle;      // Góc hiện tại (float để motion mượt)
    float targetAngle;       // Góc đích
    float startAngle;        // Góc bắt đầu motion
    
    // Motion timing
    unsigned long startTime; // Thời điểm bắt đầu (millis)
    unsigned long duration;  // Thời gian di chuyển (ms) - tự tính
    
    // Trạng thái
    bool isMoving;           // Đang di chuyển?
    
    // Cache để giảm I2C traffic
    int lastPwmSent;         // PWM đã gửi lần trước
    float lastAngleSent;     // Góc đã gửi lần trước (debug)
};

static ServoState servoStates[TOTAL_SERVOS];

// ==========================================
// CALIBRATION STATE (tách biệt motion engine)
// ==========================================
static bool s_calibrationActive = false;   // Đang trong calibration mode?
static int s_calibratingServoId = -1;      // Servo đang được calibrate (-1 = none)
static int s_calibrationPulse = 1500;      // Pulse hiện tại (us)

// ==========================================
// SERVO MAPPING - Logic ID → Physical Port + Bus
// ==========================================
struct ServoMapping {
    int physicalPort;   // Port trên PCA9685 (0-15)
    int busIndex;       // 0 = Wire (PCA #1), 1 = Wire1 (PCA #2)
};

static ServoMapping servoMappings[TOTAL_SERVOS];

// ==========================================
// KHỞI TẠO MAPPING TỪ SERVO CONFIG
// ==========================================
// Sử dụng PHYSICAL_PORTS[] array từ ServoConfig.h
// Logic ID → Physical Port → {port trên PCA, bus index}
static void initServoMappings() {
    for (int logicId = 0; logicId < TOTAL_SERVOS; logicId++) {
        int physicalPort = PHYSICAL_PORTS[logicId];
        
        // Port 0-15 → PCA9685 #1 (Wire)
        // Port 16-31 → PCA9685 #2 (Wire1)
        if (physicalPort < 16) {
            servoMappings[logicId] = {physicalPort, 0};
        } else {
            servoMappings[logicId] = {physicalPort - 16, 1};
        }
    }
}

// ==========================================
// MOTION PROFILE: Cosine Easing
// ==========================================
// Input:  t = 0.0 → 1.0 (progress)
// Output: 0.0 → 1.0 (eased progress)
// Đặc điểm: Chậm đầu, nhanh giữa, chậm cuối (ease-in-out)
static float easeInOutCosine(float t) {
    // Clamp t vào [0, 1] để tránh overshoot
    if (t <= 0.0f) return 0.0f;
    if (t >= 1.0f) return 1.0f;
    
    // Cosine easing: (1 - cos(t * PI)) / 2
    return 0.5f * (1.0f - cos(t * PI));
}

// ==========================================
// CHUYỂN ĐỔI GÓC → PWM VALUE
// ==========================================
// Sử dụng calibration của từng servo
// centerPulse là điểm neo cho góc 90° (vị trí center đã calibrate)
static int angleToPWM(int logicId, float angle) {
    if (logicId < 0 || logicId >= TOTAL_SERVOS) {
        return 307;  // ~1500us (center) fallback
    }
    
    const ServoCalibration& cal = SERVO_CALIBRATIONS[logicId];
    
    // Clamp góc vào khoảng cho phép
    if (angle < cal.minAngle) angle = cal.minAngle;
    if (angle > cal.maxAngle) angle = cal.maxAngle;
    
    // Xử lý reversed
    float effectiveAngle = cal.reversed ? (cal.maxAngle - angle + cal.minAngle) : angle;
    
    // === SỬ DỤNG centerPulse LÀM ĐIỂM NEO CHO GÓC 90° ===
    // Góc 90° → centerPulse (đã calibrate)
    // Góc 0° → minPulse
    // Góc 180° → maxPulse
    // Nội suy tuyến tính từ centerPulse
    
    float pulseWidth;
    float centerAngle = 90.0f;
    
    if (effectiveAngle <= centerAngle) {
        // Từ minAngle (0°) đến centerAngle (90°) → minPulse đến centerPulse
        float ratio = (effectiveAngle - cal.minAngle) / (centerAngle - cal.minAngle);
        pulseWidth = cal.minPulse + ratio * (cal.centerPulse - cal.minPulse);
    } else {
        // Từ centerAngle (90°) đến maxAngle (180°) → centerPulse đến maxPulse
        float ratio = (effectiveAngle - centerAngle) / (cal.maxAngle - centerAngle);
        pulseWidth = cal.centerPulse + ratio * (cal.maxPulse - cal.centerPulse);
    }
    
    // Clamp pulse
    if (pulseWidth < cal.minPulse) pulseWidth = cal.minPulse;
    if (pulseWidth > cal.maxPulse) pulseWidth = cal.maxPulse;
    
    // Chuyển pulse (us) → PWM value (0-4095)
    // 50Hz = 20000us/cycle, mỗi step = 20000/4096 ≈ 4.88us
    int pwmValue = (int)((pulseWidth * 4096.0f) / 20000.0f);
    
    return pwmValue;
}

// ==========================================
// GỬI PWM ĐẾN SERVO (với kiểm tra threshold)
// ==========================================
static void sendPWMIfNeeded(int logicId, int pwmValue) {
    if (logicId < 0 || logicId >= TOTAL_SERVOS) return;
    
    ServoState& s = servoStates[logicId];
    const ServoCalibration& cal = SERVO_CALIBRATIONS[logicId];
    
    // Chỉ gửi nếu thay đổi >= threshold
    int delta = abs(pwmValue - s.lastPwmSent);
    if (delta < cal.pwmThreshold && s.lastPwmSent != -1) {
        return;  // Bỏ qua để giảm I2C traffic
    }
    
    // Gửi PWM qua đúng bus
    ServoMapping& m = servoMappings[logicId];
    
    if (m.busIndex == 0 && pca1 != nullptr) {
        pca1->setPWM(m.physicalPort, 0, pwmValue);
    } else if (m.busIndex == 1 && pca2 != nullptr) {
        pca2->setPWM(m.physicalPort, 0, pwmValue);
    }
    
    // Cập nhật cache
    s.lastPwmSent = pwmValue;
    s.lastAngleSent = s.currentAngle;
}

// ==========================================
// TÍNH DURATION TỪ DELTA ANGLE VÀ SPEED
// ==========================================
static unsigned long calculateDuration(float deltaAngle, float speedDegPerSec) {
    if (speedDegPerSec <= 0) speedDegPerSec = 300.0f;  // Fallback
    
    // duration = |deltaAngle| / speed * 1000ms
    unsigned long duration = (unsigned long)(abs(deltaAngle) / speedDegPerSec * 1000.0f);
    
    // Clamp vào khoảng an toàn
    if (duration < MOTION_MIN_DURATION_MS) duration = MOTION_MIN_DURATION_MS;
    if (duration > MOTION_MAX_DURATION_MS) duration = MOTION_MAX_DURATION_MS;
    
    return duration;
}

// ==========================================
// KHỞI TẠO DRIVER
// ==========================================
void ServoDriver::begin() {
    Serial.println("ServoDriver: Initializing motion controller...");
    
    // Khởi tạo Bus I2C #1 (Wire)
    Wire.begin(I2C1_SDA_PIN, I2C1_SCL_PIN);
    Serial.printf("  I2C #1: SDA=%d, SCL=%d\n", I2C1_SDA_PIN, I2C1_SCL_PIN);
    
    // Khởi tạo Bus I2C #2 (Wire1)
    Wire1.begin(I2C2_SDA_PIN, I2C2_SCL_PIN);
    Serial.printf("  I2C #2: SDA=%d, SCL=%d\n", I2C2_SDA_PIN, I2C2_SCL_PIN);
    
    // Tạo 2 PCA9685 driver
    pca1 = new Adafruit_PWMServoDriver(PCA9685_ADDR_1, Wire);
    pca2 = new Adafruit_PWMServoDriver(PCA9685_ADDR_2, Wire1);
    
    // Khởi động PCA9685 #1
    pca1->begin();
    pca1->setPWMFreq(PCA9685_FREQ);
    Serial.printf("  PCA9685 #1: addr=0x%02X, freq=%dHz\n", PCA9685_ADDR_1, PCA9685_FREQ);
    
    // Khởi động PCA9685 #2
    pca2->begin();
    pca2->setPWMFreq(PCA9685_FREQ);
    Serial.printf("  PCA9685 #2: addr=0x%02X, freq=%dHz\n", PCA9685_ADDR_2, PCA9685_FREQ);
    
    // Khởi tạo mapping
    initServoMappings();
    
    // Khởi tạo trạng thái servo (mặc định góc 90°)
    for (int i = 0; i < TOTAL_SERVOS; i++) {
        servoStates[i] = {
            90.0f,   // currentAngle
            90.0f,   // targetAngle
            90.0f,   // startAngle
            0,       // startTime
            0,       // duration
            false,   // isMoving
            -1,      // lastPwmSent (-1 = chưa gửi)
            90.0f    // lastAngleSent
        };
    }
    
    Serial.printf("ServoDriver: %d servos ready (speed-based motion control)\n", TOTAL_SERVOS);
}

// ==========================================
// DI CHUYỂN SERVO - TỐC ĐỘ MẶC ĐỊNH
// ==========================================
void ServoDriver::moveTo(int logicId, float targetAngle) {
    if (logicId < 0 || logicId >= TOTAL_SERVOS) return;
    
    // Lấy tốc độ từ calibration
    float speed = SERVO_CALIBRATIONS[logicId].maxSpeedDegPerSec;
    moveTo(logicId, targetAngle, speed);
}

// ==========================================
// DI CHUYỂN SERVO - TỐC ĐỘ TÙY CHỈNH
// ==========================================
void ServoDriver::moveTo(int logicId, float targetAngle, float speedDegPerSec) {
    if (logicId < 0 || logicId >= TOTAL_SERVOS) {
        Serial.printf("ServoDriver: Invalid ID %d\n", logicId);
        return;
    }
    
    ServoState& s = servoStates[logicId];
    const ServoCalibration& cal = SERVO_CALIBRATIONS[logicId];
    
    // Clamp góc đích
    if (targetAngle < cal.minAngle) targetAngle = cal.minAngle;
    if (targetAngle > cal.maxAngle) targetAngle = cal.maxAngle;
    
    // Tính delta
    float deltaAngle = abs(targetAngle - s.currentAngle);
    
    // Bỏ qua nếu delta quá nhỏ
    if (deltaAngle < MOTION_MIN_DELTA_ANGLE) {
        s.isMoving = false;
        return;
    }
    
    // Giới hạn tốc độ
    if (speedDegPerSec > cal.maxSpeedDegPerSec) {
        speedDegPerSec = cal.maxSpeedDegPerSec;
    }
    if (speedDegPerSec <= 0) {
        speedDegPerSec = cal.maxSpeedDegPerSec;
    }
    
    // Lưu thông tin motion
    s.startAngle = s.currentAngle;
    s.targetAngle = targetAngle;
    s.startTime = millis();
    s.duration = calculateDuration(deltaAngle, speedDegPerSec);
    s.isMoving = true;
    
    Serial.printf("Servo %d: %.1f° → %.1f° (%.0f°/s, %lums)\n", 
                  logicId, s.startAngle, s.targetAngle, speedDegPerSec, s.duration);
}

// ==========================================
// DI CHUYỂN TỨC THÌ
// ==========================================
void ServoDriver::moveImmediate(int logicId, float angle) {
    if (logicId < 0 || logicId >= TOTAL_SERVOS) return;
    
    const ServoCalibration& cal = SERVO_CALIBRATIONS[logicId];
    
    // Clamp góc
    if (angle < cal.minAngle) angle = cal.minAngle;
    if (angle > cal.maxAngle) angle = cal.maxAngle;
    
    ServoState& s = servoStates[logicId];
    s.currentAngle = angle;
    s.targetAngle = angle;
    s.isMoving = false;
    
    // Gửi PWM ngay
    int pwm = angleToPWM(logicId, angle);
    s.lastPwmSent = -1;  // Force gửi
    sendPWMIfNeeded(logicId, pwm);
}

// ==========================================
// BACKWARD COMPATIBILITY - setAngle (DEPRECATED)
// ==========================================
void ServoDriver::setAngle(int logicId, int targetAngle, int centerPulse, int durationMs) {
    if (logicId < 0 || logicId >= TOTAL_SERVOS) return;
    
    ServoState& s = servoStates[logicId];
    
    // Tính tốc độ từ duration
    float deltaAngle = abs((float)targetAngle - s.currentAngle);
    
    // Bỏ qua nếu delta quá nhỏ
    if (deltaAngle < MOTION_MIN_DELTA_ANGLE) {
        s.isMoving = false;
        return;
    }
    
    // Clamp duration
    if (durationMs < (int)MOTION_MIN_DURATION_MS) durationMs = MOTION_MIN_DURATION_MS;
    if (durationMs > (int)MOTION_MAX_DURATION_MS) durationMs = MOTION_MAX_DURATION_MS;
    
    // Tính tốc độ từ duration: speed = delta / (duration / 1000)
    float speed = deltaAngle * 1000.0f / (float)durationMs;
    
    // Gọi moveTo với tốc độ đã tính
    // Nhưng override duration để giữ đúng thời gian user yêu cầu
    s.startAngle = s.currentAngle;
    s.targetAngle = constrain(targetAngle, 0, 180);
    s.startTime = millis();
    s.duration = durationMs;
    s.isMoving = true;
    
    // Note: centerPulse bị bỏ qua, dùng calibration thay thế
    (void)centerPulse;
}

// ==========================================
// CẬP NHẬT MOTION - GỌI TRONG LOOP!
// ==========================================
void ServoDriver::update() {
    unsigned long now = millis();
    
    for (int i = 0; i < TOTAL_SERVOS; i++) {
        ServoState& s = servoStates[i];
        
        if (!s.isMoving) continue;
        
        // Tính progress
        unsigned long elapsed = now - s.startTime;
        float progress = 0.0f;
        
        if (s.duration > 0) {
            progress = (float)elapsed / (float)s.duration;
        }
        
        // Clamp progress vào [0, 1]
        if (progress < 0.0f) progress = 0.0f;
        if (progress > 1.0f) progress = 1.0f;
        
        if (progress >= 1.0f) {
            // Motion hoàn thành
            s.currentAngle = s.targetAngle;
            s.isMoving = false;
        } else {
            // Áp dụng motion profile (cosine easing)
            float easedProgress = easeInOutCosine(progress);
            s.currentAngle = s.startAngle + (s.targetAngle - s.startAngle) * easedProgress;
        }
        
        // Gửi PWM (có kiểm tra threshold)
        int pwm = angleToPWM(i, s.currentAngle);
        sendPWMIfNeeded(i, pwm);
    }
}

// ==========================================
// LẤY GÓC HIỆN TẠI
// ==========================================
float ServoDriver::getCurrentAngle(int logicId) {
    if (logicId < 0 || logicId >= TOTAL_SERVOS) return 90.0f;
    return servoStates[logicId].currentAngle;
}

// ==========================================
// LẤY GÓC ĐÍCH
// ==========================================
float ServoDriver::getTargetAngle(int logicId) {
    if (logicId < 0 || logicId >= TOTAL_SERVOS) return 90.0f;
    return servoStates[logicId].targetAngle;
}

// ==========================================
// KIỂM TRA ĐANG DI CHUYỂN
// ==========================================
bool ServoDriver::isMoving(int logicId) {
    if (logicId < 0 || logicId >= TOTAL_SERVOS) return false;
    return servoStates[logicId].isMoving;
}

bool ServoDriver::isAnyMoving() {
    for (int i = 0; i < TOTAL_SERVOS; i++) {
        if (servoStates[i].isMoving) return true;
    }
    return false;
}

// ==========================================
// ĐỢI CHO ĐẾN KHI HOÀN THÀNH (có timeout)
// ==========================================
// Timeout 5 giây để tránh treo nếu có lỗi logic
static const unsigned long WAIT_TIMEOUT_MS = 5000;

void ServoDriver::waitUntilDone() {
    unsigned long startWait = millis();
    
    while (isAnyMoving()) {
        update();
        yield();  // Cho phép ESP32 xử lý background tasks
        
        // Kiểm tra timeout
        if (millis() - startWait > WAIT_TIMEOUT_MS) {
            Serial.println("WARNING: waitUntilDone() timeout - forcing stop!");
            // Force stop tất cả servo
            for (int i = 0; i < TOTAL_SERVOS; i++) {
                servoStates[i].isMoving = false;
            }
            break;
        }
    }
}

// ==========================================
// CALIBRATION API IMPLEMENTATION
// ==========================================

// Helper: Gửi pulse trực tiếp (không qua threshold)
static void sendPulseDirectly(int logicId, int pulseUs) {
    if (logicId < 0 || logicId >= TOTAL_SERVOS) return;
    
    // Clamp pulse vào khoảng an toàn
    pulseUs = constrain(pulseUs, SERVO_MIN_PULSE, SERVO_MAX_PULSE);
    
    // Chuyển pulse → PWM value
    int pwmValue = (int)((pulseUs * 4096.0f) / 20000.0f);
    
    // Gửi PWM trực tiếp
    ServoMapping& m = servoMappings[logicId];
    
    if (m.busIndex == 0 && pca1 != nullptr) {
        pca1->setPWM(m.physicalPort, 0, pwmValue);
    } else if (m.busIndex == 1 && pca2 != nullptr) {
        pca2->setPWM(m.physicalPort, 0, pwmValue);
    }
}

void ServoDriver::enableCalibration(int logicId) {
    if (logicId < 0 || logicId >= TOTAL_SERVOS) {
        Serial.printf("Calibration: Invalid servo ID %d\n", logicId);
        return;
    }
    
    // Dừng mọi motion đang chạy
    for (int i = 0; i < TOTAL_SERVOS; i++) {
        servoStates[i].isMoving = false;
    }
    
    s_calibrationActive = true;
    s_calibratingServoId = logicId;
    s_calibrationPulse = SERVO_CALIBRATIONS[logicId].centerPulse;  // Bắt đầu từ center
    
    // Gửi pulse center ngay
    sendPulseDirectly(logicId, s_calibrationPulse);
    
    Serial.println("========================================");
    Serial.printf("CALIBRATION MODE: Servo %d\n", logicId);
    Serial.printf("  Center: %d us\n", SERVO_CALIBRATIONS[logicId].centerPulse);
    Serial.printf("  Current: %d us\n", s_calibrationPulse);
    Serial.println("========================================");
}

void ServoDriver::setCalibrationPulse(int pulseUs) {
    if (!s_calibrationActive || s_calibratingServoId < 0) {
        Serial.println("Calibration: Not in calibration mode!");
        return;
    }
    
    // Clamp pulse
    pulseUs = constrain(pulseUs, SERVO_MIN_PULSE, SERVO_MAX_PULSE);
    s_calibrationPulse = pulseUs;
    
    // Gửi pulse trực tiếp
    sendPulseDirectly(s_calibratingServoId, pulseUs);
    
    // In thông tin ra Serial để người dùng ghi lại
    Serial.printf("[CALIB] Servo %d → %d us\n", s_calibratingServoId, pulseUs);
}

int ServoDriver::getCalibrationPulse() {
    return s_calibrationPulse;
}

void ServoDriver::disableCalibration() {
    if (!s_calibrationActive) return;
    
    Serial.println("========================================");
    Serial.printf("CALIBRATION RESULT: Servo %d\n", s_calibratingServoId);
    Serial.printf("  Final Pulse: %d us\n", s_calibrationPulse);
    Serial.println("  (Ghi thông số này vào ServoConfig.h)");
    Serial.println("========================================");
    
    s_calibrationActive = false;
    s_calibratingServoId = -1;
    // Giữ pulse hiện tại, không reset
}

bool ServoDriver::isCalibrating() {
    return s_calibrationActive;
}

int ServoDriver::getCalibratingServoId() {
    return s_calibratingServoId;
}
