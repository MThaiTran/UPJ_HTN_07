#include "FanModule.h"
#include "Config.h"

namespace {
    struct ModeConfig {
        FanModule::FanMode mode;
        const char* label;
        int pwmValue; // -1 cho Auto, 0-255 cho Manual
    };

    // Helper đổi phần trăm sang giá trị PWM (0-255)
    int pwmFromPercent(int percent) {
        return (constrain(percent, 0, 100) * ((1 << PWM_RES) - 1)) / 100;
    }

    const ModeConfig kModeList[] = {
        {FanModule::FanMode::Auto,       "AUTO",    -1},
        {FanModule::FanMode::Manual_30,  "FAN 30%",  30}, // Lưu phần trăm để tính sau
        {FanModule::FanMode::Manual_70,  "FAN 70%",  70},
        {FanModule::FanMode::Manual_100, "FAN MAX",  100},
        {FanModule::FanMode::Off,        "FAN OFF",  0}
    };
}

void FanModule::begin() {
    ledcAttach(FAN_PIN, PWM_FREQ, PWM_RES);
    setMode(FanMode::Auto);
}

void FanModule::setMode(FanMode mode) {
    currentMode = mode;
}

void FanModule::cycleMode() {
    int next = (static_cast<int>(currentMode) + 1) % static_cast<int>(FanMode::Count);
    currentMode = static_cast<FanMode>(next);
}

void FanModule::update(unsigned long nowMs, float temperatureC, bool emergencyForceMax) {
    int targetPwm = resolveTargetPwm(temperatureC, emergencyForceMax);
    
    // Chỉ ghi vào hardware nếu giá trị PWM thay đổi (Tránh nhiễu)
    if (targetPwm != appliedPwm) {
        ledcWrite(FAN_PIN, targetPwm);
        appliedPwm = targetPwm;
    }
}

int FanModule::resolveTargetPwm(float temperatureC, bool emergencyForceMax) const {
    // 1. Ưu tiên cao nhất: KHẨN CẤP (Cháy/Gas) -> Quạt hút tối đa để đuổi khói
    if (emergencyForceMax) return pwmFromPercent(100);

    // 2. Các chế độ thủ công
    if (currentMode != FanMode::Auto) {
        // Tìm giá trị PWM trong bảng config
        for (const auto& m : kModeList) {
            if (m.mode == currentMode) return pwmFromPercent(m.pwmValue);
        }
        return 0;
    }

    // 3. Chế độ AUTO (Dựa trên nhiệt độ)
    if (isnan(temperatureC)) return 0; // Sensor lỗi -> Tắt quạt an toàn

    if (temperatureC <= FAN_AUTO_TEMP_MIN_C) return pwmFromPercent(FAN_AUTO_PWM_MIN_PERCENT);
    if (temperatureC >= FAN_AUTO_TEMP_MAX_C) return pwmFromPercent(FAN_AUTO_PWM_MAX_PERCENT);

    // Nội suy tuyến tính (Linear Interpolation) cho quạt chạy mượt
    float ratio = (temperatureC - FAN_AUTO_TEMP_MIN_C) / (FAN_AUTO_TEMP_MAX_C - FAN_AUTO_TEMP_MIN_C);
    int percent = FAN_AUTO_PWM_MIN_PERCENT + ratio * (FAN_AUTO_PWM_MAX_PERCENT - FAN_AUTO_PWM_MIN_PERCENT);
    return pwmFromPercent(percent);
}

const char* FanModule::getModeLabel() const {
    for (const auto& m : kModeList) {
        if (m.mode == currentMode) return m.label;
    }
    return "UNKNOWN";
}