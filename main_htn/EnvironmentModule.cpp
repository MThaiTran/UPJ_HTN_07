#include "EnvironmentModule.h"

#include "Config.h"
#include "Logger.h"

void EnvironmentModule::begin() {
  pinMode(LIGHT_SENSOR_PIN, INPUT);
  pinMode(RAIN_SENSOR_PIN, INPUT);
  lastSampleMs = millis();

  logModule("LDR", "Initialized on GPIO36 (VP)");
  logModule("RAIN", "Initialized on GPIO39 (VN)");
}

void EnvironmentModule::update(unsigned long nowMs) {
  if (nowMs - lastSampleMs < LIGHT_RAIN_SAMPLE_INTERVAL_MS) {
    return;
  }

  int ldrValue = analogRead(LIGHT_SENSOR_PIN);
  int rainValue = analogRead(RAIN_SENSOR_PIN);
  lastLdrValue = ldrValue;
  lastRainValue = rainValue;

  LightState nextLightState = ldrValue >= LDR_BRIGHT_THRESHOLD_ADC ? LightState::Bright : LightState::Dark;
  RainState nextRainState = rainValue < RAIN_WET_THRESHOLD_ADC ? RainState::Wet : RainState::Dry;

  if (nextLightState != lightState) {
    // logModule("LDR", nextLightState == LightState::Bright ? "BRIGHT" : "DARK");
    lightState = nextLightState;
  }

  if (nextRainState != rainState) {
    // logModule("RAIN", nextRainState == RainState::Wet ? "WET" : "DRY");
    rainState = nextRainState;
  }

  String msg = "ADC=" + String(ldrValue) + " TH=" + String(LDR_BRIGHT_THRESHOLD_ADC);
  msg += lightState == LightState::Bright ? " BRIGHT" : " DARK";
  // logModule("LDR", msg);

  msg = "ADC=" + String(rainValue) + " TH=" + String(RAIN_WET_THRESHOLD_ADC);
  msg += rainState == RainState::Wet ? " WET" : " DRY";
  // logModule("RAIN", msg);

  lastSampleMs = nowMs;
}

bool EnvironmentModule::isDark() const {
  return lightState == LightState::Dark;
}

bool EnvironmentModule::isRaining() const {
  return rainState == RainState::Wet;
}

EnvironmentModule::LightState EnvironmentModule::getLightState() const {
  return lightState;
}

EnvironmentModule::RainState EnvironmentModule::getRainState() const {
  return rainState;
}

int EnvironmentModule::getLightAdc() const {
  return lastLdrValue;
}

int EnvironmentModule::getRainAdc() const {
  return lastRainValue;
}
