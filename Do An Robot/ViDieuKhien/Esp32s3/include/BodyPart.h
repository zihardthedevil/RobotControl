#ifndef BODY_PART_H
#define BODY_PART_H

#include <Arduino.h>
#include "ServoDriver.h"

// Class BodyPart đại diện cho một nhóm servo (ví dụ: Tay trái, Chân phải, Đầu)
class BodyPart {
private:
    int _numServos;
    int* _ports;         // Mảng lưu ID cổng vật lý
    int* _centerPulses;  // Mảng lưu xung cân bằng (center pulse)

public:
    // Constructor
    // ports: mảng chứa các port ID
    // centerPulses: mảng chứa xung cân bằng tương ứng cho từng servo
    BodyPart(int numServos, int* ports, int* centerPulses);
    ~BodyPart();

    // Cập nhật center pulse nếu cần
    void setCenterPulses(int* centerPulses);

    // Di chuyển toàn bộ bộ phận đến các góc tương ứng
    // angles: mảng chứa góc (0-180) cho từng servo
    void setAngles(int* angles, int timeMs = 1000);

    // Điều khiển 1 servo cụ thể trong nhóm
    // index: thứ tự servo logic trong nhóm (0, 1, 2...)
    void setServo(int index, int angle, int timeMs = 1000);
    
    // Lấy số lượng servo
    int getNumServos() { return _numServos; }
    
    // Lấy Port ID thực tế
    int getPort(int index);
};

#endif
