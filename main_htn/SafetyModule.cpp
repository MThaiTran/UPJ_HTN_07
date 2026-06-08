#include "SafetyModule.h"

#include "Config.h"
#include "Logger.h"

void SafetyModule::setRelayState(bool enabled) {
  relayOn = enabled;
  bool outputLevel = RELAY_ACTIVE_LOW ? !enabled : enabled;
  digitalWrite(RELAY_PIN, outputLevel ? HIGH : LOW);
}

void SafetyModule::logPirState(bool motionDetected) {
  if (motionDetected != lastPirState) {
    logModule("PIR", motionDetected ? "MOTION DETECTED" : "NO MOTION");
    lastPirState = motionDetected;
  }
}

void SafetyModule::begin() {
  pinMode(RELAY_PIN, OUTPUT);
  setRelayState(false);
  logModule("RELAY", "Initialized OFF");

  pinMode(GAS_SENSOR_PIN, INPUT);
  pinMode(PIR_PIN, INPUT);
  lastGasSampleMs = millis();
  lastPirSampleMs = millis();

  lastPirState = digitalRead(PIR_PIN) == HIGH;
  motionState = lastPirState ? MotionState::MotionDetected : MotionState::NoMotion;
  logModule("PIR", lastPirState ? "MOTION DETECTED" : "NO MOTION");
}

void SafetyModule::update(unsigned long nowMs) {
  if (nowMs - lastGasSampleMs >= GAS_SAMPLE_INTERVAL_MS) {
    if (!gasMonitoringEnabled) {
      safetyState = SafetyState::Normal;
      setRelayState(false);
      // logModule("GAS", "Monitoring disabled");
      lastGasSampleMs = nowMs;
    } else {
    int gasValue = analogRead(GAS_SENSOR_PIN);
    bool gasAlert = gasValue >= GAS_THRESHOLD;
    safetyState = gasAlert ? SafetyState::Emergency : SafetyState::Normal;
    setRelayState(gasAlert);

    String gasMsg = "ADC=" + String(gasValue) + " TH=" + String(GAS_THRESHOLD);
    // logModule("GAS", gasMsg);
    // logModule("RELAY", gasAlert ? "ON (MQ2 alarm)" : "OFF (MQ2 normal)");
    lastGasSampleMs = nowMs;
    }
  }

  if (nowMs - lastPirSampleMs >= PIR_SAMPLE_INTERVAL_MS) {
    bool pirMotion = digitalRead(PIR_PIN) == HIGH;
    motionState = pirMotion ? MotionState::MotionDetected : MotionState::NoMotion;
    logPirState(pirMotion);
    lastPirSampleMs = nowMs;
  }
}

bool SafetyModule::isGasAlertActive() const {
  return safetyState == SafetyState::Emergency;
}

bool SafetyModule::isMotionDetected() const {
  return motionState == MotionState::MotionDetected;
}

void SafetyModule::setGasMonitoringEnabled(bool enabled) {
  if (gasMonitoringEnabled == enabled) {
    return;
  }

  gasMonitoringEnabled = enabled;
  if (!gasMonitoringEnabled) {
    safetyState = SafetyState::Normal;
    setRelayState(false);
  }

  logModule("GAS", gasMonitoringEnabled ? "Monitoring enabled" : "Monitoring disabled");
}

void SafetyModule::toggleGasMonitoringEnabled() {
  setGasMonitoringEnabled(!gasMonitoringEnabled);
}

bool SafetyModule::isGasMonitoringEnabled() const {
  return gasMonitoringEnabled;
}

SafetyModule::SafetyState SafetyModule::getSafetyState() const {
  return safetyState;
}

SafetyModule::MotionState SafetyModule::getMotionState() const {
  return motionState;
}
