#include "RobotManager.h"
#include "ServoConfig.h"

RobotManager::RobotManager(BodyPart* head, BodyPart* lArm, BodyPart* rArm, BodyPart* lLeg, BodyPart* rLeg) {
    _head = head;
    _leftArm = lArm;
    _rightArm = rArm;
    _leftLeg = lLeg;
    _rightLeg = rLeg;
}

void RobotManager::begin() {
    ServoDriver::begin();
    delay(200);
    
    // Khởi động servo theo từng nhóm để giảm spike dòng
    // Thời gian di chuyển dài hơn (3000ms) để mượt và tiết kiệm dòng
    Serial.println("RobotManager: Soft start - initializing servos in groups...");
    
    // Nhóm 1: Đầu (1 servo)
    int headAngles[] = {STAND_HEAD};
    _head->setAngles(headAngles, 3000);
    delay(300);  // Đợi nguồn ổn định
    
    // Nhóm 2: Hai tay (6 servo)
    _leftArm->setAngles((int*)STAND_LEFT_ARM, 3000);
    _rightArm->setAngles((int*)STAND_RIGHT_ARM, 3000);
    delay(300);
    
    // Nhóm 3: Hai chân (10 servo) - chia nhỏ hơn nếu cần
    _leftLeg->setAngles((int*)STAND_LEFT_LEG, 3000);
    delay(150);
    _rightLeg->setAngles((int*)STAND_RIGHT_LEG, 3000);
    
    Serial.println("RobotManager: Soft start completed!");
}

void RobotManager::setServoRaw(int id, int angle, int timeMs) {
    // Map ID 0-16 vào đúng bộ phận
    if (id == 0) {
        _head->setServo(0, angle, timeMs);
    } else if (id >= 1 && id <= 3) {
        _leftArm->setServo(id - 1, angle, timeMs);
    } else if (id >= 4 && id <= 6) {
        _rightArm->setServo(id - 4, angle, timeMs);
    } else if (id >= 7 && id <= 11) {
        _leftLeg->setServo(id - 7, angle, timeMs);
    } else if (id >= 12 && id <= 16) {
        _rightLeg->setServo(id - 12, angle, timeMs);
    }
}

// === TRIỂN KHAI CÁC POSE ===
// Lưu ý: Góc 90 độ được giả định là góc trung tâm/thẳng.
// Cần tinh chỉnh lại các con số này dựa trên thực tế lắp ráp.

void RobotManager::poseStand(int t) {
    // Sử dụng góc từ ServoConfig.h
    int headAngles[] = {STAND_HEAD};
    
    _head->setAngles(headAngles, t);
    _leftArm->setAngles((int*)STAND_LEFT_ARM, t);
    _rightArm->setAngles((int*)STAND_RIGHT_ARM, t);
    _leftLeg->setAngles((int*)STAND_LEFT_LEG, t);
    _rightLeg->setAngles((int*)STAND_RIGHT_LEG, t);
}

void RobotManager::poseSquat(int t) {
    // Giữ tay và đầu thẳng, chỉ gập chân
    int headAngles[] = {90};
    int armAngles[] = {90, 90, 90}; 
    
    // Hông gập (dự đoán +30 độ), Gối gập (-60 độ), Cổ chân bù (+30 độ) để giữ thăng bằng
    // Giả sử hướng gập dương/âm tùy cơ khí. 
    // Demo: HipPitch=120, Knee=30, Ankle=120
    int legSquat[] = {90, 90, 120, 30, 120}; 
    
    _head->setAngles(headAngles, t);
    _leftArm->setAngles(armAngles, t);
    _rightArm->setAngles(armAngles, t);
    _leftLeg->setAngles(legSquat, t);
    _rightLeg->setAngles(legSquat, t);
}

void RobotManager::poseHello(int t) {
    // Chân và đầu giữ thẳng (hoặc gọi poseStand trước)
    poseStand(t); 
    
    // Tay phải giơ lên vẫy
    // Vai nâng lên (180), Khuỷu gập (45), Tay vẫy
    int rightArmHello[] = {170, 45, 120}; 
    
    _rightArm->setAngles(rightArmHello, t);
}

void RobotManager::poseRespect(int t) {
    // Cúi chào: Gập hông về phía trước
    int headBow[] = {90};
    int armDown[] = {0, 0, 90}; // Tay ép sát người
    
    // Gập hông Pitch
    int legBow[] = {90, 90, 135, 90, 90}; 
    
    _head->setAngles(headBow, t);
    _leftArm->setAngles(armDown, t);
    _rightArm->setAngles(armDown, t);
    _leftLeg->setAngles(legBow, t);
    _rightLeg->setAngles(legBow, t);
}

void RobotManager::poseRelax(int t) {
    // Về tư thế an toàn, giảm tải
    // Hơi trùng gối nhẹ
    int legRelax[] = {90, 90, 100, 80, 100}; 
    int armRelax[] = {45, 45, 90};
    int headRelax[] = {90};
    
    _head->setAngles(headRelax, t);
    _leftArm->setAngles(armRelax, t);
    _rightArm->setAngles(armRelax, t);
    _leftLeg->setAngles(legRelax, t);
    _rightLeg->setAngles(legRelax, t);
}
