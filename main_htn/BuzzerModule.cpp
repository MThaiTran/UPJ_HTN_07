#include "BuzzerModule.h"

#include "Config.h"
#include "Logger.h"

void BuzzerModule::begin() {
  ledcAttach(BUZZER_PIN, BUZZER_FREQ_LOW_HZ, 8);
  setSilent();
}

void BuzzerModule::setTone(int toneHz) {
  ledcWriteTone(BUZZER_PIN, toneHz > 0 ? toneHz : 0);
}

void BuzzerModule::setSilent() {
  setTone(0);
  modeState = ModeState::Silent;
  sequenceStep = 0;
  currentFreqHz = BUZZER_FREQ_LOW_HZ;
  sweepUp = true;
}

void BuzzerModule::startBeep(unsigned long nowMs) {
  modeState = ModeState::Beep;
  stepStartedMs = nowMs;
  setTone(BUZZER_BEEP_FREQ_HZ);
}

void BuzzerModule::startWelcome(unsigned long nowMs) {
  modeState = ModeState::Welcome;
  sequenceStep = 0;
  stepStartedMs = nowMs;
  setTone(WELCOME_TONE_1_HZ);
}

void BuzzerModule::startAccessDenied(unsigned long nowMs) {
  modeState = ModeState::AccessDenied;
  sequenceStep = 0;
  stepStartedMs = nowMs;
  setTone(BUZZER_BEEP_FREQ_HZ);
}

void BuzzerModule::startHardReset(unsigned long nowMs) {
  modeState = ModeState::HardReset;
  sequenceStep = 0;
  stepStartedMs = nowMs;
  setTone(BUZZER_BEEP_FREQ_HZ);
}

void BuzzerModule::startEnrollResetBlink(unsigned long nowMs) {
  modeState = ModeState::EnrollResetBlink;
  sequenceStep = 0;
  stepStartedMs = nowMs;
  setTone(RFID_ENROLL_RESET_TONE_HZ);
}

void BuzzerModule::triggerWelcome() {
  if (modeState == ModeState::Wailing) {
    return;
  }

  startWelcome(millis());
}

void BuzzerModule::triggerBeep() {
  if (modeState == ModeState::Wailing) {
    return;
  }

  startBeep(millis());
}

void BuzzerModule::triggerAccessDenied() {
  if (modeState == ModeState::Wailing) {
    return;
  }

  startAccessDenied(millis());
}

void BuzzerModule::triggerHardReset() {
  if (modeState == ModeState::Wailing) {
    return;
  }

  startHardReset(millis());
}

void BuzzerModule::setEnrollReminderEnabled(bool enabled) {
  if (enrollReminderEnabled == enabled) {
    return;
  }

  enrollReminderEnabled = enabled;
  if (enabled) {
    lastEnrollReminderMs = millis() - ENROLL_REMINDER_INTERVAL_MS;
  }
}

void BuzzerModule::triggerEnrollResetBlink() {
  if (modeState == ModeState::Wailing) {
    return;
  }

  startEnrollResetBlink(millis());
}

void BuzzerModule::updateWailing(unsigned long nowMs) {
  if (nowMs - stepStartedMs < BUZZER_WAILING_STEP_INTERVAL_MS) {
    return;
  }

  if (sweepUp) {
    currentFreqHz += BUZZER_WAILING_STEP_HZ;
    if (currentFreqHz >= BUZZER_WAILING_MAX_HZ) {
      currentFreqHz = BUZZER_WAILING_MAX_HZ;
      sweepUp = false;
    }
  } else {
    currentFreqHz -= BUZZER_WAILING_STEP_HZ;
    if (currentFreqHz <= BUZZER_WAILING_MIN_HZ) {
      currentFreqHz = BUZZER_WAILING_MIN_HZ;
      sweepUp = true;
    }
  }

  setTone(currentFreqHz);
  stepStartedMs = nowMs;
}

void BuzzerModule::updateBeep(unsigned long nowMs) {
  if (nowMs - stepStartedMs >= BUZZER_BEEP_MS) {
    setSilent();
  }
}

void BuzzerModule::updateWelcome(unsigned long nowMs) {
  if (sequenceStep == 0) {
    if (nowMs - stepStartedMs >= WELCOME_TONE_1_MS) {
      sequenceStep = 1;
      stepStartedMs = nowMs;
      setTone(WELCOME_TONE_2_HZ);
    }
    return;
  }

  if (sequenceStep == 1 && nowMs - stepStartedMs >= WELCOME_TONE_2_MS) {
    setSilent();
  }
}

void BuzzerModule::updateAccessDenied(unsigned long nowMs) {
  int maxSteps = ACCESS_DENIED_BEEP_COUNT * 2;
  if (sequenceStep >= maxSteps) {
    setSilent();
    return;
  }

  bool toneOnStep = (sequenceStep % 2) == 0;
  unsigned long targetMs = toneOnStep ? ACCESS_DENIED_BEEP_ON_MS : ACCESS_DENIED_BEEP_OFF_MS;
  if (nowMs - stepStartedMs < targetMs) {
    return;
  }

  sequenceStep += 1;
  stepStartedMs = nowMs;

  if (sequenceStep >= maxSteps) {
    setSilent();
    return;
  }

  bool nextToneOn = (sequenceStep % 2) == 0;
  setTone(nextToneOn ? BUZZER_BEEP_FREQ_HZ : 0);
}

void BuzzerModule::updateHardReset(unsigned long nowMs) {
  int maxSteps = HARD_RESET_BEEP_COUNT * 2;
  if (sequenceStep >= maxSteps) {
    setSilent();
    return;
  }

  bool toneOnStep = (sequenceStep % 2) == 0;
  unsigned long targetMs = toneOnStep ? HARD_RESET_BEEP_ON_MS : HARD_RESET_BEEP_OFF_MS;
  if (nowMs - stepStartedMs < targetMs) {
    return;
  }

  sequenceStep += 1;
  stepStartedMs = nowMs;

  if (sequenceStep >= maxSteps) {
    setSilent();
    return;
  }

  bool nextToneOn = (sequenceStep % 2) == 0;
  setTone(nextToneOn ? BUZZER_BEEP_FREQ_HZ : 0);
}

void BuzzerModule::updateEnrollResetBlink(unsigned long nowMs) {
  int maxSteps = RFID_ENROLL_RESET_BLINK_COUNT * 2;
  if (sequenceStep >= maxSteps) {
    setSilent();
    return;
  }

  bool toneOnStep = (sequenceStep % 2) == 0;
  unsigned long targetMs = toneOnStep ? RFID_ENROLL_RESET_ON_MS : RFID_ENROLL_RESET_OFF_MS;
  if (nowMs - stepStartedMs < targetMs) {
    return;
  }

  sequenceStep += 1;
  stepStartedMs = nowMs;

  if (sequenceStep >= maxSteps) {
    setSilent();
    return;
  }

  bool nextToneOn = (sequenceStep % 2) == 0;
  setTone(nextToneOn ? RFID_ENROLL_RESET_TONE_HZ : 0);
}

void BuzzerModule::update(unsigned long nowMs, bool emergencyActive) {
  if (emergencyActive) {
    if (modeState != ModeState::Wailing) {
      modeState = ModeState::Wailing;
      currentFreqHz = BUZZER_WAILING_MIN_HZ;
      sweepUp = true;
      stepStartedMs = nowMs;
      setTone(currentFreqHz);
      // logModule("BUZZER", "Mode=WAILING");
    }

    updateWailing(nowMs);
    return;
  }

  if (modeState == ModeState::Wailing) {
    setSilent();
    // logModule("BUZZER", "Mode=SILENT");
    return;
  }

  if (modeState == ModeState::Beep) {
    updateBeep(nowMs);
    return;
  }

  if (modeState == ModeState::Welcome) {
    updateWelcome(nowMs);
    return;
  }

  if (modeState == ModeState::AccessDenied) {
    updateAccessDenied(nowMs);
    return;
  }

  if (modeState == ModeState::HardReset) {
    updateHardReset(nowMs);
    return;
  }

  if (modeState == ModeState::EnrollResetBlink) {
    updateEnrollResetBlink(nowMs);
    return;
  }

  if (modeState == ModeState::Silent && enrollReminderEnabled) {
    if (nowMs - lastEnrollReminderMs >= ENROLL_REMINDER_INTERVAL_MS) {
      startBeep(nowMs);
      lastEnrollReminderMs = nowMs;
    }
    return;
  }
}

BuzzerModule::ModeState BuzzerModule::getModeState() const {
  return modeState;
}
