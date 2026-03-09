#ifndef SERVO_CONFIG_H
#define SERVO_CONFIG_H

// ====================================================================
// FILE CẤU HÌNH SERVO - ROBOT 17-DOF
// ====================================================================
// File này chứa toàn bộ cấu hình phần cứng cho robot.
// Bạn chỉ cần chỉnh sửa file này để thay đổi port mapping và xung cân bằng.

// -------------------- CẤU HÌNH I2C (PCA9685) --------------------
// Bus I2C #1 (Wire) - cho PCA9685 #1
const int I2C1_SDA_PIN = 8;
const int I2C1_SCL_PIN = 9;

// Bus I2C #2 (Wire1) - cho PCA9685 #2
const int I2C2_SDA_PIN = 42;
const int I2C2_SCL_PIN = 41;

// Địa chỉ I2C của 2 module PCA9685
// PCA9685 #1: servo port 0-15
// PCA9685 #2: servo port 16-31
const uint8_t PCA9685_ADDR_1 = 0x40;
const uint8_t PCA9685_ADDR_2 = 0x40;  // Cùng địa chỉ vì khác bus I2C

// Cấu hình PWM
const int PCA9685_FREQ = 50;  // 50Hz cho servo RC
const int SERVO_MIN_PULSE = 500;   // Pulse tối thiểu (us) - global default
const int SERVO_MAX_PULSE = 2500;  // Pulse tối đa (us) - global default

// -------------------- CALIBRATION SERVO --------------------
// Mỗi servo có thể có calibration riêng để điều chỉnh chính xác
// Struct này được dùng trong ServoDriver để điều khiển mượt mà

struct ServoCalibration {
    int minAngle;              // Góc tối thiểu (độ), thường 0
    int maxAngle;              // Góc tối đa (độ), thường 180
    int minPulse;              // Pulse tại minAngle (us)
    int maxPulse;              // Pulse tại maxAngle (us)
    int centerPulse;           // Pulse tại 90° - dùng cho calibration/debug
    float maxSpeedDegPerSec;   // Tốc độ tối đa (deg/s), MG996R: ~300
    int pwmThreshold;          // Ngưỡng thay đổi PWM để gửi I2C (1-3)
    bool reversed;             // Đảo chiều servo
};

// Calibration mặc định cho MG996R
// Tốc độ MG996R: ~0.17s/60° @ 4.8V = 353 deg/s (dùng 300 cho an toàn)
const ServoCalibration DEFAULT_CALIBRATION = {
    0,      // minAngle
    180,    // maxAngle
    500,    // minPulse
    2500,   // maxPulse
    1500,   // centerPulse
    300.0f, // maxSpeedDegPerSec
    2,      // pwmThreshold (chân = 1, tay = 2)
    false   // reversed
};

// Calibration riêng cho từng servo (index = logic ID 0-16)
// Có thể điều chỉnh sau khi calibrate từng servo
const ServoCalibration SERVO_CALIBRATIONS[] = {
    // ID 0: Đầu
    {0, 180, 500, 2500, 1500, 300.0f, 2, false},
    
    // ID 1-3: Tay Trái (Bả vai, Vai, Khuỷu tay)
    {0, 180, 500, 2500, 1500, 300.0f, 2, false},  // Bả vai (Shoulder Roll)
    {0, 180, 500, 2500, 1500, 300.0f, 2, false},  // Vai (Shoulder Pitch)
    {0, 180, 500, 2500, 1500, 300.0f, 2, false},  // Khuỷu tay (Elbow)
    
    // ID 4-6: Tay Phải (Bả vai, Vai, Khuỷu tay) - ĐÃ CALIBRATE
    {0, 180, 500, 2500, 1860, 300.0f, 2, false},  // Bả vai - centerPulse=1860
    {0, 180, 500, 2500, 1810, 300.0f, 2, false},  // Vai - centerPulse=1810
    {0, 180, 500, 2500, 1840, 300.0f, 2, false},  // Khuỷu tay - centerPulse=1840
    
    // ID 7-11: Chân Trái (Hông ngang, Đùi dọc, Đầu gối, Cổ chân dọc, Cổ chân ngang)
    {0, 180, 500, 2500, 1500, 250.0f, 1, false},  // Hông ngang (Hip Roll)
    {0, 180, 500, 2500, 1500, 250.0f, 1, false},  // Đùi dọc (Hip Pitch)
    {0, 180, 500, 2500, 1500, 250.0f, 1, false},  // Đầu gối (Knee Joint)
    {0, 180, 500, 2500, 1500, 250.0f, 1, false},  // Cổ chân dọc (Ankle Pitch)
    {0, 180, 500, 2500, 1500, 250.0f, 1, false},  // Cổ chân ngang (Ankle Roll)
    
    // ID 12-16: Chân Phải (Hông ngang, Đùi dọc, Đầu gối, Cổ chân dọc, Cổ chân ngang)
    {0, 180, 500, 2500, 1500, 250.0f, 1, false},  // Hông ngang (Hip Roll)
    {0, 180, 500, 2500, 1500, 250.0f, 1, false},  // Đùi dọc (Hip Pitch)
    {0, 180, 500, 2500, 1500, 250.0f, 1, false},  // Đầu gối (Knee Joint)
    {0, 180, 500, 2500, 1500, 250.0f, 1, false},  // Cổ chân dọc (Ankle Pitch)
    {0, 180, 500, 2500, 1500, 250.0f, 1, false},  // Cổ chân ngang (Ankle Roll)
};

// Motion timing constraints
const unsigned long MOTION_MIN_DURATION_MS = 50;    // Tối thiểu 50ms
const unsigned long MOTION_MAX_DURATION_MS = 3000;  // Tối đa 3 giây
const float MOTION_MIN_DELTA_ANGLE = 0.5f;          // Bỏ qua nếu < 0.5°

// -------------------- LOGIC ID (cố định theo robot) --------------------
// Logic ID là số thứ tự của servo trên robot, KHÔNG đổi.
// Dùng để code tham chiếu đến servo theo vị trí trên robot.

// Đầu (1 servo) - Logic ID: 0
const int HEAD_ID = 0;

// Tay Trái (3 servo: Bả vai, Vai, Khuỷu tay) - Logic ID: 1-3
const int LEFT_ARM_IDS[] = {1, 2, 3};

// Tay Phải (3 servo: Bả vai, Vai, Khuỷu tay) - Logic ID: 4-6
const int RIGHT_ARM_IDS[] = {4, 5, 6};

// Chân Trái (5 servo: Hông ngang, Đùi dọc, Đầu gối, Cổ chân dọc, Cổ chân ngang) - Logic ID: 7-11
const int LEFT_LEG_IDS[] = {7, 8, 9, 10, 11};

// Chân Phải (5 servo: Hông ngang, Đùi dọc, Đầu gối, Cổ chân dọc, Cổ chân ngang) - Logic ID: 12-16
const int RIGHT_LEG_IDS[] = {12, 13, 14, 15, 16};

// -------------------- PHYSICAL PORT MAPPING --------------------
// Physical port là chân cắm thực tế trên PCA9685.
// Bạn có thể thay đổi tự do theo cách đấu dây thực tế.
// Format: PHYSICAL_PORT[logic_id] = physical_port_number
// Port 0-15: PCA9685 #1 (Wire)
// Port 16-31: PCA9685 #2 (Wire1), sẽ được trừ 16 khi gửi

const int PHYSICAL_PORTS[17] = {
    30,      // Logic ID 0 (Đầu)              → Physical Port 30
    26,      // Logic ID 1 (Bả vai trái)      → Physical Port 26
    25,      // Logic ID 2 (Vai trái)         → Physical Port 25
    24,      // Logic ID 3 (Khuỷu tay trái)   → Physical Port 24
    21,      // Logic ID 4 (Bả vai phải)      → Physical Port 21
    22,      // Logic ID 5 (Vai phải)         → Physical Port 22
    23,      // Logic ID 6 (Khuỷu tay phải)   → Physical Port 23
    27,      // Logic ID 7 (Hông ngang trái)  → Physical Port 27
    12,      // Logic ID 8 (Đùi dọc trái)     → Physical Port 12
    13,      // Logic ID 9 (Đầu gối trái)     → Physical Port 13
    14,      // Logic ID 10 (Cổ chân dọc trái) → Physical Port 14
    15,      // Logic ID 11 (Cổ chân ngang trái) → Physical Port 15
    20,      // Logic ID 12 (Hông ngang phải) → Physical Port 20
    3,       // Logic ID 13 (Đùi dọc phải)    → Physical Port 3
    2,       // Logic ID 14 (Đầu gối phải)    → Physical Port 2
    1,       // Logic ID 15 (Cổ chân dọc phải) → Physical Port 1
    0        // Logic ID 16 (Cổ chân ngang phải) → Physical Port 0
};

// -------------------- XUNG CÂN BẰNG (Center Pulse) --------------------
// Đây là giá trị xung (microseconds) khi servo ở trạng thái CÂN BẰNG/ĐỨNG THẲNG.
// 
// Mỗi servo khác nhau có thể có xung cân bằng khác nhau (thường là 1500us ±100us).
// Bạn cần điều chỉnh từng con số dưới đây để robot đứng thẳng đẹp.
//
// Cách điều chỉnh:
// 1. Chọn mode "Tùy chỉnh" trên web, kéo slider về 90° (giữa)
// 2. Nếu servo chưa thẳng, thay đổi giá trị CENTER_PULSE của servo đó
//    - Nếu servo nghiêng sang trái: TĂNG giá trị (ví dụ 1500 → 1550)
//    - Nếu servo nghiêng sang phải: GIẢM giá trị (ví dụ 1500 → 1450)
// 3. Upload lại code và kiểm tra
//
// Lưu ý: Xung hợp lệ nằm trong khoảng 500-2500us

// Đầu (xung khi đầu nhìn thẳng)
const int HEAD_CENTER_PULSE = 1500;

// Tay Trái (Bả vai, Vai, Khuỷu tay - xung khi tay thả thẳng xuống)
const int LEFT_ARM_CENTER_PULSES[] = {1400, 1700, 1950};

// Tay Phải (Bả vai, Vai, Khuỷu tay - xung khi tay thả thẳng xuống)
const int RIGHT_ARM_CENTER_PULSES[] = {1860, 1810, 1840};

// Chân Trái (Hông ngang, Đùi dọc, Đầu gối, Cổ chân dọc, Cổ chân ngang - xung khi đứng thẳng)
const int LEFT_LEG_CENTER_PULSES[] = {1500, 1500, 1500, 1500, 1500};

// Chân Phải (Hông ngang, Đùi dọc, Đầu gối, Cổ chân dọc, Cổ chân ngang - xung khi đứng thẳng)
const int RIGHT_LEG_CENTER_PULSES[] = {1500, 1500, 1500, 1500, 1500};

// -------------------- GÓC ĐỨNG NGHIÊM (Stand Pose) --------------------
// Góc tính theo độ (0-180), đại diện cho tư thế đứng thẳng
// Với hệ thống xung cân bằng, góc 90° sẽ tương ứng với CENTER_PULSE

// Đầu
const int STAND_HEAD = 90;

// Tay Trái (Bả vai, Vai, Khuỷu tay)
const int STAND_LEFT_ARM[] = {90, 90, 90};

// Tay Phải (Bả vai, Vai, Khuỷu tay)
const int STAND_RIGHT_ARM[] = {90, 90, 90};

// Chân Trái (Hông ngang, Đùi dọc, Đầu gối, Cổ chân dọc, Cổ chân ngang)
const int STAND_LEFT_LEG[] = {90, 90, 90, 90, 90};

// Chân Phải (Hông ngang, Đùi dọc, Đầu gối, Cổ chân dọc, Cổ chân ngang)
const int STAND_RIGHT_LEG[] = {90, 90, 90, 90, 90};

// -------------------- TÊN CÁC KHỚP --------------------
// (Không sử dụng trong code hiện tại, comment để tránh lỗi multiple definition)
// const char* SERVO_NAMES[] = {
//     "Đầu",                                      // 0
//     "Bả Vai Trái", "Vai Trái", "Khuỷu Tay Trái",       // 1-3
//     "Bả Vai Phải", "Vai Phải", "Khuỷu Tay Phải",       // 4-6
//     "Hông Ngang Trái", "Đùi Dọc Trái", "Đầu Gối Trái", "Cổ Chân Dọc Trái", "Cổ Chân Ngang Trái",  // 7-11
//     "Hông Ngang Phải", "Đùi Dọc Phải", "Đầu Gối Phải", "Cổ Chân Dọc Phải", "Cổ Chân Ngang Phải"   // 12-16
// };

#endif
