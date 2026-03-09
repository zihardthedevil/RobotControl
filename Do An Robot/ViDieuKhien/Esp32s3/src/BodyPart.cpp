#include "BodyPart.h"

BodyPart::BodyPart(int numServos, int* ports, int* centerPulses) {
    _numServos = numServos;
    
    // Cấp phát bộ nhớ động
    _ports = new int[_numServos];
    _centerPulses = new int[_numServos];
    
    for(int i=0; i<_numServos; i++) {
        _ports[i] = ports[i];
        _centerPulses[i] = centerPulses[i];
    }
}

BodyPart::~BodyPart() {
    delete[] _ports;
    delete[] _centerPulses;
}

void BodyPart::setCenterPulses(int* centerPulses) {
    if(centerPulses == nullptr) return;
    for(int i=0; i<_numServos; i++) {
        _centerPulses[i] = centerPulses[i];
    }
}

void BodyPart::setAngles(int* angles, int timeMs) {
    for(int i=0; i<_numServos; i++) {
        int port = _ports[i];
        int angle = angles[i];
        int centerPulse = _centerPulses[i];
        
        ServoDriver::setAngle(port, angle, centerPulse, timeMs);
    }
}

void BodyPart::setServo(int index, int angle, int timeMs) {
    if(index >= 0 && index < _numServos) {
        int port = _ports[index];
        int centerPulse = _centerPulses[index];
        ServoDriver::setAngle(port, angle, centerPulse, timeMs);
    }
}

int BodyPart::getPort(int index) {
     if(index >= 0 && index < _numServos) {
        return _ports[index];
    }
    return -1;
}
