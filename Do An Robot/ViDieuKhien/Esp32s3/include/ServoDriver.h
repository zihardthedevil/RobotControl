#ifndef SERVO_DRIVER_H
#define SERVO_DRIVER_H

#include <Arduino.h>

// ==========================================
// SERVO DRIVER - Motion Controller
// ==========================================
// Điều khiển servo qua PCA9685 với:
// - Speed-based control (tự tính duration từ tốc độ)
// - Motion profile mượt (cosine easing)
// - Calibration riêng cho từng servo
// - Giảm I2C traffic (chỉ gửi khi thay đổi đáng kể)

// Tổng số servo robot sử dụng
#define TOTAL_SERVOS 17

class ServoDriver {
public:
    // ==========================================
    // KHỞI TẠO
    // ==========================================
    // Khởi tạo 2 bus I2C và 2 PCA9685
    static void begin();

    // ==========================================
    // ĐIỀU KHIỂN SERVO - API MỚI
    // ==========================================
    
    // Di chuyển servo đến góc với tốc độ mặc định (từ calibration)
    // Duration tự tính = |deltaAngle| / maxSpeed
    static void moveTo(int logicId, float targetAngle);
    
    // Di chuyển servo với tốc độ tùy chỉnh (deg/s)
    static void moveTo(int logicId, float targetAngle, float speedDegPerSec);
    
    // Di chuyển tức thì (không animation) - dùng khi cần phản hồi nhanh
    static void moveImmediate(int logicId, float angle);

    // ==========================================
    // BACKWARD COMPATIBILITY (DEPRECATED)
    // ==========================================
    
    // [DEPRECATED] Giữ lại cho tương thích với BodyPart và RobotManager
    // Sẽ gọi moveTo() bên trong với tốc độ được điều chỉnh từ durationMs
    static void setAngle(int logicId, int targetAngle, int centerPulse, int durationMs);

    // ==========================================
    // MOTION UPDATE - GỌI TRONG LOOP!
    // ==========================================
    
    // Cập nhật motion cho tất cả servo đang di chuyển
    // BẮT BUỘC phải gọi trong loop() để animation hoạt động
    static void update();

    // ==========================================
    // TRẠNG THÁI
    // ==========================================
    
    // Lấy góc hiện tại của servo
    static float getCurrentAngle(int logicId);
    
    // Lấy góc đích của servo
    static float getTargetAngle(int logicId);
    
    // Kiểm tra servo có đang di chuyển không
    static bool isMoving(int logicId);
    
    // Kiểm tra có servo nào đang di chuyển không
    static bool isAnyMoving();
    
    // Đợi cho đến khi tất cả servo dừng (sử dụng trong setup, không dùng trong loop)
    // Lưu ý: Hàm này vẫn gọi update() bên trong, không dùng delay()
    static void waitUntilDone();

    // ==========================================
    // CALIBRATION API (tách biệt motion engine)
    // ==========================================
    // Dùng để cân chỉnh servo thủ công.
    // KHÔNG sử dụng motion engine, gửi PWM trực tiếp.
    
    // Bật calibration cho 1 servo
    // Sau khi gọi, chỉ servo này nhận lệnh calibration
    static void enableCalibration(int logicId);
    
    // Gửi pulse trực tiếp (microseconds)
    // Chỉ hoạt động khi đang trong calibration mode
    static void setCalibrationPulse(int pulseUs);
    
    // Lấy pulse hiện tại đang calibrate
    static int getCalibrationPulse();
    
    // Tắt calibration, servo giữ nguyên vị trí hiện tại
    static void disableCalibration();
    
    // Kiểm tra đang trong calibration mode
    static bool isCalibrating();
    
    // Lấy ID servo đang calibrate (-1 nếu không có)
    static int getCalibratingServoId();
};

#endif
