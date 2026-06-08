#pragma once

#include <Arduino.h>

class LEDModule {
 public:
  enum class LEDStatus {
    Off = 0,
    On,
    Blinking,
  };

  void begin();
  void update(unsigned long nowMs);
  
  // LED 1 control
  void setLED1(bool on);
  void setLED1Blinking(unsigned long intervalMs);
  bool isLED1On() const;
  LEDStatus getLED1Status() const;

  // LED 2 control
  void setLED2(bool on);
  void setLED2Blinking(unsigned long intervalMs);
  bool isLED2On() const;
  LEDStatus getLED2Status() const;

  // Both LEDs
  void setAllLEDs(bool on);
  void stopAllBlinking();

 private:
  void updateLED(int pin, bool& isOn, LEDStatus& status, unsigned long& lastToggleMs, unsigned long blinkInterval);

  bool led1On = false;
  bool led2On = false;
  LEDStatus led1Status = LEDStatus::Off;
  LEDStatus led2Status = LEDStatus::Off;
  unsigned long led1BlinkIntervalMs = 500;
  unsigned long led2BlinkIntervalMs = 500;
  unsigned long led1LastToggleMs = 0;
  unsigned long led2LastToggleMs = 0;
};
