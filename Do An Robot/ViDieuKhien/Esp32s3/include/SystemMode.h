#ifndef SYSTEM_MODE_H
#define SYSTEM_MODE_H

// ==========================================
// SYSTEM MODE - Chế độ hoạt động của robot
// ==========================================
// Hệ thống có 2 chế độ tách biệt hoàn toàn:
// - CONTROL: Robot hoạt động bình thường (motion controller)
// - CALIBRATION: Cân chỉnh servo (gửi PWM trực tiếp)

enum class SystemMode {
    CONTROL,      // Chế độ điều khiển - dùng motion engine
    CALIBRATION   // Chế độ cân chỉnh - gửi PWM trực tiếp
};

// Biến global lưu mode hiện tại
extern SystemMode g_systemMode;

// Hàm chuyển đổi mode
inline void setSystemMode(SystemMode mode) {
    g_systemMode = mode;
}

inline SystemMode getSystemMode() {
    return g_systemMode;
}

inline bool isControlMode() {
    return g_systemMode == SystemMode::CONTROL;
}

inline bool isCalibrationMode() {
    return g_systemMode == SystemMode::CALIBRATION;
}

#endif
