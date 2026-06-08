#pragma once
#include <Arduino.h>

class ServoModule {
 public:
  enum class DoorState { Closed = 0, Open };
  enum class WindowState { Closed = 0, Open };

  void begin();
  // Update nhận thêm biến isRaining để xử lý logic an toàn cho Window
  void update(unsigned long nowMs, bool isRaining);
  
  void requestDoorOpen(unsigned long nowMs, unsigned long holdMs);
  void toggleManualDoor();
  void toggleManualWindow(); // Đổi từ setWindowOpen sang toggle
  void setEmergencyOpenAll(bool enabled);

  bool isDoorOpen() const { return doorState == DoorState::Open; }
  bool isWindowOpen() const { return windowState == WindowState::Open; }

 private:
  uint32_t calculateDuty(int pulseUs);
  void writeHardware(bool doorOpen, bool windowOpen);

  uint32_t dutyOpen = 0;
  uint32_t dutyClosed = 0;

  unsigned long doorOpenUntilMs = 0;
  bool manualDoorOpen = false;
  bool manualWindowOpen = false; // Trạng thái Toggle của cửa sổ
  bool emergencyOpenAll = false;

  DoorState doorState = DoorState::Closed;
  WindowState windowState = WindowState::Open;
};