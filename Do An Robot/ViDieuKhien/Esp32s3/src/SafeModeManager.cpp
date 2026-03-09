#include "SafeModeManager.h"
#include "esp_task_wdt.h"  // Để reset watchdog

// ==========================================
// HELPER: Di chuyển 1 servo và chờ
// ==========================================
void SafeModeManager::moveServoAndWait(int logicId, int angle, int timeMs) {
    // Tính tốc độ từ thời gian
    // Giảm tốc độ 4 lần để servo di chuyển mượt hơn
    float speed = 22500.0f / (float)timeMs;
    
    ServoDriver::moveTo(logicId, (float)angle, speed);
    
    // Chờ servo di chuyển + update liên tục
    // Quan trọng: phải reset watchdog thường xuyên
    unsigned long start = millis();
    while (millis() - start < (unsigned long)timeMs) {
        ServoDriver::update();
        esp_task_wdt_reset();  // Reset watchdog timer
        vTaskDelay(pdMS_TO_TICKS(10));  // Cho phép các task khác chạy
    }
    
    // Reset watchdog một lần nữa
    esp_task_wdt_reset();
}

// ==========================================
// POSE: STAND (Đứng nghiêm) - Tuần tự
// ==========================================
void SafeModeManager::poseStandSafe(int delayPerServo) {
    Serial.println("SafeMode: poseStandSafe - right arm only");
    
    // === TẠM THỜI CHỈ TAY PHẢI (demo test) ===
    
    // Đầu - TẠM KHÓA
    // moveServoAndWait(0, STAND_HEAD, delayPerServo);
    
    // Tay trái (1, 2, 3) - TẠM KHÓA
    // moveServoAndWait(1, STAND_LEFT_ARM[0], delayPerServo);
    // moveServoAndWait(2, STAND_LEFT_ARM[1], delayPerServo);
    // moveServoAndWait(3, STAND_LEFT_ARM[2], delayPerServo);
    
    // Tay phải (4, 5, 6) - CHỈ GIỮ LẠI
    moveServoAndWait(4, STAND_RIGHT_ARM[0], delayPerServo);
    moveServoAndWait(5, STAND_RIGHT_ARM[1], delayPerServo);
    moveServoAndWait(6, STAND_RIGHT_ARM[2], delayPerServo);
    
    // Chân trái (7, 8, 9, 10, 11) - TẠM KHÓA
    // moveServoAndWait(7, STAND_LEFT_LEG[0], delayPerServo);
    // moveServoAndWait(8, STAND_LEFT_LEG[1], delayPerServo);
    // moveServoAndWait(9, STAND_LEFT_LEG[2], delayPerServo);
    // moveServoAndWait(10, STAND_LEFT_LEG[3], delayPerServo);
    // moveServoAndWait(11, STAND_LEFT_LEG[4], delayPerServo);
    
    // Chân phải (12, 13, 14, 15, 16) - TẠM KHÓA
    // moveServoAndWait(12, STAND_RIGHT_LEG[0], delayPerServo);
    // moveServoAndWait(13, STAND_RIGHT_LEG[1], delayPerServo);
    // moveServoAndWait(14, STAND_RIGHT_LEG[2], delayPerServo);
    // moveServoAndWait(15, STAND_RIGHT_LEG[3], delayPerServo);
    // moveServoAndWait(16, STAND_RIGHT_LEG[4], delayPerServo);
    
    Serial.println("SafeMode: poseStandSafe - done");
}

// ==========================================
// POSE: SQUAT (Hạ thấp) - Tuần tự
// ==========================================
void SafeModeManager::poseSquatSafe(int delayPerServo) {
    Serial.println("SafeMode: poseSquatSafe - sequential");
    
    // Góc cho squat
    int legSquat[] = {90, 90, 120, 30, 120};
    
    // Đầu
    moveServoAndWait(0, 90, delayPerServo);
    
    // Tay (giữ thẳng)
    for (int i = 1; i <= 6; i++) {
        moveServoAndWait(i, 90, delayPerServo);
    }
    
    // Chân trái
    moveServoAndWait(7, legSquat[0], delayPerServo);
    moveServoAndWait(8, legSquat[1], delayPerServo);
    moveServoAndWait(9, legSquat[2], delayPerServo);
    moveServoAndWait(10, legSquat[3], delayPerServo);
    moveServoAndWait(11, legSquat[4], delayPerServo);
    
    // Chân phải
    moveServoAndWait(12, legSquat[0], delayPerServo);
    moveServoAndWait(13, legSquat[1], delayPerServo);
    moveServoAndWait(14, legSquat[2], delayPerServo);
    moveServoAndWait(15, legSquat[3], delayPerServo);
    moveServoAndWait(16, legSquat[4], delayPerServo);
    
    Serial.println("SafeMode: poseSquatSafe - done");
}

// ==========================================
// POSE: HELLO (Vẫy tay) - CHỈ 3 servo tay phải
// ==========================================
void SafeModeManager::poseHelloSafe(int delayPerServo) {
    Serial.println("SafeMode: poseHelloSafe - right arm only, sequential");
    
    // Tay phải vẫy: ID 4 (Bả vai), 5 (Vai), 6 (Khuỷu tay)
    // Thực hiện tuần tự từ ID nhỏ -> lớn
    
    moveServoAndWait(4, 45, delayPerServo);  // Bả vai -> 170 deg
    moveServoAndWait(5, 180, delayPerServo);   // Vai -> 45 deg
    moveServoAndWait(6, 180, delayPerServo);  // Khuỷu tay -> 120 deg
    
    Serial.println("SafeMode: poseHelloSafe - done");
}

// ==========================================
// POSE: RESPECT (Cúi chào) - Tuần tự
// ==========================================
void SafeModeManager::poseRespectSafe(int delayPerServo) {
    Serial.println("SafeMode: poseRespectSafe - sequential");
    
    int armDown[] = {0, 0, 90};
    int legBow[] = {90, 90, 135, 90, 90};
    
    // Đầu
    moveServoAndWait(0, 90, delayPerServo);
    
    // Tay trái
    moveServoAndWait(1, armDown[0], delayPerServo);
    moveServoAndWait(2, armDown[1], delayPerServo);
    moveServoAndWait(3, armDown[2], delayPerServo);
    
    // Tay phải
    moveServoAndWait(4, armDown[0], delayPerServo);
    moveServoAndWait(5, armDown[1], delayPerServo);
    moveServoAndWait(6, armDown[2], delayPerServo);
    
    // Chân trái
    for (int i = 0; i < 5; i++) {
        moveServoAndWait(7 + i, legBow[i], delayPerServo);
    }
    
    // Chân phải
    for (int i = 0; i < 5; i++) {
        moveServoAndWait(12 + i, legBow[i], delayPerServo);
    }
    
    Serial.println("SafeMode: poseRespectSafe - done");
}

// ==========================================
// POSE: RELAX (Nghỉ ngơi) - Tuần tự
// ==========================================
void SafeModeManager::poseRelaxSafe(int delayPerServo) {
    Serial.println("SafeMode: poseRelaxSafe - sequential");
    
    int armRelax[] = {45, 45, 90};
    int legRelax[] = {90, 90, 100, 80, 100};
    
    // Đầu
    moveServoAndWait(0, 90, delayPerServo);
    
    // Tay trái
    moveServoAndWait(1, armRelax[0], delayPerServo);
    moveServoAndWait(2, armRelax[1], delayPerServo);
    moveServoAndWait(3, armRelax[2], delayPerServo);
    
    // Tay phải
    moveServoAndWait(4, armRelax[0], delayPerServo);
    moveServoAndWait(5, armRelax[1], delayPerServo);
    moveServoAndWait(6, armRelax[2], delayPerServo);
    
    // Chân trái
    for (int i = 0; i < 5; i++) {
        moveServoAndWait(7 + i, legRelax[i], delayPerServo);
    }
    
    // Chân phải
    for (int i = 0; i < 5; i++) {
        moveServoAndWait(12 + i, legRelax[i], delayPerServo);
    }
    
    Serial.println("SafeMode: poseRelaxSafe - done");
}
