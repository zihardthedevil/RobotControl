#ifndef ROBOT_MANAGER_H
#define ROBOT_MANAGER_H

#include <Arduino.h>
#include "BodyPart.h"

// ID Mapping Table (0-16)
// 0: Head
// 1-3: Left Arm
// 4-6: Right Arm
// 7-11: Left Leg
// 12-16: Right Leg

class RobotManager {
private:
    BodyPart* _head;
    BodyPart* _leftArm;
    BodyPart* _rightArm;
    BodyPart* _leftLeg;
    BodyPart* _rightLeg;

public:
    RobotManager(BodyPart* head, BodyPart* lArm, BodyPart* rArm, BodyPart* lLeg, BodyPart* rLeg);
    
    // Khởi tạo Serial và đưa về tư thế đứng
    void begin();
    
    // Điều khiển từng servo theo ID logic (0-16) từ Web
    void setServoRaw(int id, int angle, int timeMs = 500);
    
    // === CÁC TƯ THẾ MẪU (POSES) ===
    
    // Đứng nghiêm: Tất cả về 90 độ (hoặc góc thẳng)
    void poseStand(int timeMs = 1000);
    
    // Hạ thấp trọng tâm: Gập gối
    void poseSquat(int timeMs = 1000);
    
    // Vẫy tay chào: Tay phải đưa lên vẫy
    void poseHello(int timeMs = 1000);
    
    // Cúi chào: Gập hông
    void poseRespect(int timeMs = 1000);
    
    // Nghỉ: Thả lỏng (hoặc về tư thế ngồi an toàn)
    void poseRelax(int timeMs = 1000);
};

#endif
