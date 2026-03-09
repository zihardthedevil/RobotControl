#include <Arduino.h>
#include "ServoConfig.h"
#include "ServoDriver.h"
#include "RobotManager.h"
#include "SafeModeManager.h"
#include "WebServerHandler.h"
#include "SystemMode.h"
#include "CalibrationServer.h"

// ==========================================
// MAIN - ĐIỂM KHỞI ĐẦU
// ==========================================
// Hệ thống có 2 mode: CONTROL và CALIBRATION
// - CONTROL: Robot hoạt động bình thường
// - CALIBRATION: Cân chỉnh servo thủ công

// Biến global SystemMode (định nghĩa trong SystemMode.h)
SystemMode g_systemMode = SystemMode::CONTROL;

// Khởi tạo các bộ phận robot với logic IDs và center pulses
BodyPart head(1, (int*)&HEAD_ID, (int*)&HEAD_CENTER_PULSE);
BodyPart leftArm(3, (int*)LEFT_ARM_IDS, (int*)LEFT_ARM_CENTER_PULSES);
BodyPart rightArm(3, (int*)RIGHT_ARM_IDS, (int*)RIGHT_ARM_CENTER_PULSES);
BodyPart leftLeg(5, (int*)LEFT_LEG_IDS, (int*)LEFT_LEG_CENTER_PULSES);
BodyPart rightLeg(5, (int*)RIGHT_LEG_IDS, (int*)RIGHT_LEG_CENTER_PULSES);

// Khởi tạo trình quản lý robot
RobotManager myRobot(&head, &leftArm, &rightArm, &leftLeg, &rightLeg);

// Khởi tạo Safe Mode manager (điều khiển servo tuần tự)
SafeModeManager safeMode;

// Khởi tạo 2 Web Server (tách biệt)
WebServerHandler webServer(&myRobot, &safeMode);
CalibrationServer calibServer;

// ==========================================
// SETUP
// ==========================================
void setup() {
    Serial.begin(115200);
    Serial.println("=================================");
    Serial.println("  ROBOT 17-DOF - Đang khởi động  ");
    Serial.println("=================================");
    
    // Khởi động robot (kết nối servo, đưa về tư thế đứng)
    myRobot.begin();
    
    // Mặc định: Control Mode
    g_systemMode = SystemMode::CONTROL;
    webServer.begin();
    
    Serial.println("");
    Serial.println("✓ HỆ THỐNG SẴN SÀNG!");
    Serial.println("➜ Kết nối WiFi: Robot_17DOF");
    Serial.println("➜ Mật khẩu: 12345678");
    Serial.println("➜ Truy cập: http://192.168.4.1");
    Serial.println("");
    Serial.println("💡 Để vào Calibration Mode:");
    Serial.println("   Gửi 'C' qua Serial Monitor");
    Serial.println("=================================");
}

// ==========================================
// LOOP
// ==========================================
void loop() {
    // Kiểm tra lệnh chuyển mode từ Serial
    if (Serial.available()) {
        char cmd = Serial.read();
        
        // 'C' hoặc 'c' = vào Calibration Mode
        if (cmd == 'C' || cmd == 'c') {
            if (g_systemMode != SystemMode::CALIBRATION) {
                Serial.println("\n>>> ENTERING CALIBRATION MODE <<<\n");
                webServer.stop();  // Stop control server trước
                g_systemMode = SystemMode::CALIBRATION;
                calibServer.begin();
            }
        }
        // 'X' hoặc 'x' = thoát về Control Mode
        else if (cmd == 'X' || cmd == 'x') {
            if (g_systemMode != SystemMode::CONTROL) {
                Serial.println("\n>>> RETURNING TO CONTROL MODE <<<\n");
                ServoDriver::disableCalibration();
                calibServer.stop();
                g_systemMode = SystemMode::CONTROL;
                webServer.begin();  // Restart control server
            }
        }
    }
    
    // Xử lý theo mode hiện tại
    switch (g_systemMode) {
        case SystemMode::CONTROL:
            // Motion controller + Web control
            ServoDriver::update();
            webServer.loop();
            break;
            
        case SystemMode::CALIBRATION:
            // KHÔNG gọi ServoDriver::update() - gửi PWM trực tiếp
            calibServer.loop();
            break;
    }
}