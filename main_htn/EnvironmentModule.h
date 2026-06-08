#pragma once

#include <Arduino.h>

class EnvironmentModule {
 public:
  enum class LightState {
    Dark = 0,
    Bright,
  };

  enum class RainState {
    Dry = 0,
    Wet,
  };

  void begin();
  void update(unsigned long nowMs);
  bool isDark() const;
  bool isRaining() const;
  LightState getLightState() const;
  RainState getRainState() const;
  int getLightAdc() const;
  int getRainAdc() const;

 private:
  LightState lightState = LightState::Dark;
  RainState rainState = RainState::Dry;
  int lastLdrValue = 0;
  int lastRainValue = 0;
  unsigned long lastSampleMs = 0;
};
