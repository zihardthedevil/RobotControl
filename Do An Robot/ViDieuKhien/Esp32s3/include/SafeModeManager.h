#ifndef SAFE_MODE_MANAGER_H
#define SAFE_MODE_MANAGER_H

#include <Arduino.h>
#include "ServoDriver.h"
#include "ServoConfig.h"

// ==========================================
// SAFE MODE MANAGER - Điều khiển servo tuần tự
// ==========================================
// Class này điều khiển servo theo thứ tự từng con một
// để giảm tải nguồn và dễ quan sát debug.
// Servo ID nhỏ được thực hiện trước.

class SafeModeManager {
public:
    SafeModeManager() {}
    
    // === CÁC TƯ THẾ MẪU (SAFE VERSION) ===
    
    // Đứng nghiêm - tuần tự
    void poseStandSafe(int delayPerServo = 300);
    
    // Hạ thấp - tuần tự
    void poseSquatSafe(int delayPerServo = 300);
    
    // Vẫy tay - CHỈ tay phải (3 servo: 4, 5, 6)
    void poseHelloSafe(int delayPerServo = 500);
    
    // Cúi chào - tuần tự
    void poseRespectSafe(int delayPerServo = 300);
    
    // Nghỉ ngơi - tuần tự  
    void poseRelaxSafe(int delayPerServo = 300);
    
private:
    // Helper: Di chuyển 1 servo và chờ hoàn thành
    void moveServoAndWait(int logicId, int angle, int timeMs);
};

#endif
