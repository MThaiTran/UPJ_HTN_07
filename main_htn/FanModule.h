#pragma once
#include <Arduino.h>

class FanModule {
 public:
  enum class FanMode {
    Auto = 0,
    Manual_30,
    Manual_70,
    Manual_100, // Đổi 90 thành 100 cho "đã"
    Off,
    Count // Để dùng cho việc modulo xoay vòng
  };

  void begin();
  void update(unsigned long nowMs, float temperatureC, bool emergencyForceMax);
  
  void cycleMode();             // Nhấn phím 5 để đổi mode
  void setMode(FanMode mode);   // Nhấn phím 0 để tắt nhanh
  
  FanMode getMode() const { return currentMode; }
  const char* getModeLabel() const;
  int getCurrentPwm() const { return appliedPwm; }

 private:
  int resolveTargetPwm(float temperatureC, bool emergencyForceMax) const;
  
  FanMode currentMode = FanMode::Auto;
  int appliedPwm = 0;
};