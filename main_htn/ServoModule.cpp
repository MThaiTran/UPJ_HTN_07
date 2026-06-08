#include "ServoModule.h"
#include "Config.h"
#include "Logger.h"

uint32_t ServoModule::calculateDuty(int pulseUs) {
    const uint32_t maxDuty = (1UL << SERVO_PWM_RES) - 1UL;
    return static_cast<uint32_t>((static_cast<uint64_t>(pulseUs) * maxDuty) / 20000UL);
}

void ServoModule::begin() {
    ledcAttach(SERVO_1_PIN, SERVO_PWM_FREQ, SERVO_PWM_RES);
    ledcAttach(SERVO_2_PIN, SERVO_PWM_FREQ, SERVO_PWM_RES);
    dutyOpen = calculateDuty(SERVO_PULSE_ON_US);
    dutyClosed = calculateDuty(SERVO_PULSE_OFF_US);

    writeHardware(false, false);
}

void ServoModule::writeHardware(bool doorOpen, bool windowOpen) {
    ledcWrite(SERVO_1_PIN, doorOpen ? dutyOpen : dutyClosed);
    bool windowPhysicalOpen = SERVO_WINDOW_INVERT_DIRECTION ? !windowOpen : windowOpen;
    ledcWrite(SERVO_2_PIN, windowPhysicalOpen ? dutyOpen : dutyClosed);
}

void ServoModule::update(unsigned long nowMs, bool isRaining) {
    // 1. Logic Cửa chính (giữ nguyên)
    bool shouldDoorOpen = emergencyOpenAll || (nowMs < doorOpenUntilMs) || manualDoorOpen;

    // 2. Logic Cửa sổ (QUAN TRỌNG): 
    // Cửa chỉ mở khi: (Có cháy) HOẶC (Bạn bấm Remote mở VÀ trời KHÔNG mưa)
    bool shouldWindowOpen = emergencyOpenAll || (manualWindowOpen && !isRaining);

    DoorState nextDoor = shouldDoorOpen ? DoorState::Open : DoorState::Closed;
    WindowState nextWindow = shouldWindowOpen ? WindowState::Open : WindowState::Closed;

    // Chỉ ghi xuống phần cứng khi có sự thay đổi trạng thái
    if (nextDoor != doorState || nextWindow != windowState) {
        doorState = nextDoor;
        windowState = nextWindow;
        writeHardware(shouldDoorOpen, shouldWindowOpen);
        
        logModule("SERVO", shouldWindowOpen ? "Window: OPENED" : "Window: CLOSED");
    }
}

void ServoModule::toggleManualDoor() {
    manualDoorOpen = !manualDoorOpen;
}

void ServoModule::toggleManualWindow() {
    manualWindowOpen = !manualWindowOpen;
}

void ServoModule::requestDoorOpen(unsigned long nowMs, unsigned long holdMs) {
    unsigned long target = nowMs + holdMs;
    if (target > doorOpenUntilMs) doorOpenUntilMs = target;
}

void ServoModule::setEmergencyOpenAll(bool enabled) {
    emergencyOpenAll = enabled;
}