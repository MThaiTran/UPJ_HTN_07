#pragma once

#include <Arduino.h>

class BuzzerModule {
 public:
  enum class ModeState {
    Silent = 0,
    Beep,
    Welcome,
    AccessDenied,
    HardReset,
    Wailing,
    EnrollResetBlink,
  };

  void begin();
  void update(unsigned long nowMs, bool emergencyActive);
  void triggerBeep();
  void triggerWelcome();
  void triggerAccessDenied();
  void triggerHardReset();
  void setEnrollReminderEnabled(bool enabled);
  void triggerEnrollResetBlink();
  ModeState getModeState() const;

 private:
  void setTone(int toneHz);
  void setSilent();
  void startBeep(unsigned long nowMs);
  void startWelcome(unsigned long nowMs);
  void startAccessDenied(unsigned long nowMs);
  void startHardReset(unsigned long nowMs);
  void startEnrollResetBlink(unsigned long nowMs);
  void updateBeep(unsigned long nowMs);
  void updateWailing(unsigned long nowMs);
  void updateWelcome(unsigned long nowMs);
  void updateAccessDenied(unsigned long nowMs);
  void updateHardReset(unsigned long nowMs);
  void updateEnrollResetBlink(unsigned long nowMs);

  ModeState modeState = ModeState::Silent;
  unsigned long stepStartedMs = 0;
  unsigned long lastEnrollReminderMs = 0;
  int sequenceStep = 0;
  bool sweepUp = true;
  int currentFreqHz = 0;
  bool enrollReminderEnabled = false;
};
