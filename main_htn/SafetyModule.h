#pragma once

#include <Arduino.h>

class SafetyModule {
 public:
  enum class SafetyState {
    Normal = 0,
    Emergency,
  };

  enum class MotionState {
    NoMotion = 0,
    MotionDetected,
  };

  void begin();
  void update(unsigned long nowMs);
  bool isGasAlertActive() const;
  bool isMotionDetected() const;
  void setGasMonitoringEnabled(bool enabled);
  void toggleGasMonitoringEnabled();
  bool isGasMonitoringEnabled() const;
  SafetyState getSafetyState() const;
  MotionState getMotionState() const;

 private:
  void setRelayState(bool enabled);
  void logPirState(bool motionDetected);

  unsigned long lastGasSampleMs = 0;
  unsigned long lastPirSampleMs = 0;
  bool relayOn = false;
  bool lastPirState = false;
  bool gasMonitoringEnabled = true;
  MotionState motionState = MotionState::NoMotion;
  SafetyState safetyState = SafetyState::Normal;
};
