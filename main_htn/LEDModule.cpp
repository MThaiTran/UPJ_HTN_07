#include "LEDModule.h"

#include "Config.h"
#include "Logger.h"

namespace {
void writeLed2(bool on) {
  if (LED_2_PIN < 0) {
    return;
  }
  bool outputHigh = LED_2_ACTIVE_LOW ? !on : on;
  digitalWrite(LED_2_PIN, outputHigh ? HIGH : LOW);
}
}

void LEDModule::begin() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  logModule("LED1", "Initialized (GPIO " + String(LED_PIN) + ")");

  if (LED_2_PIN >= 0) {
    pinMode(LED_2_PIN, OUTPUT);
    writeLed2(false);
    logModule("LED2", "Initialized (GPIO " + String(LED_2_PIN) + ")");
  } else {
    logModule("LED2", "Not configured");
  }

  led1On = false;
  led2On = false;
  led1Status = LEDStatus::Off;
  led2Status = LEDStatus::Off;
}

void LEDModule::update(unsigned long nowMs) {
  // Update LED 1 blinking
  if (led1Status == LEDStatus::Blinking) {
    if (nowMs - led1LastToggleMs >= led1BlinkIntervalMs) {
      led1On = !led1On;
      digitalWrite(LED_PIN, led1On ? HIGH : LOW);
      led1LastToggleMs = nowMs;
    }
  }

  // Update LED 2 blinking
  if (led2Status == LEDStatus::Blinking && LED_2_PIN >= 0) {
    if (nowMs - led2LastToggleMs >= led2BlinkIntervalMs) {
      led2On = !led2On;
      writeLed2(led2On);
      led2LastToggleMs = nowMs;
    }
  }
}

void LEDModule::setLED1(bool on) {
  if (led1On == on && led1Status != LEDStatus::Blinking) {
    return;
  }
  led1On = on;
  led1Status = on ? LEDStatus::On : LEDStatus::Off;
  digitalWrite(LED_PIN, on ? HIGH : LOW);
  logModule("LED1", on ? "ON" : "OFF");
}

void LEDModule::setLED1Blinking(unsigned long intervalMs) {
  led1Status = LEDStatus::Blinking;
  led1BlinkIntervalMs = intervalMs;
  led1LastToggleMs = millis();
  logModule("LED1", "BLINKING (" + String(intervalMs) + "ms)");
}

bool LEDModule::isLED1On() const {
  return led1On;
}

LEDModule::LEDStatus LEDModule::getLED1Status() const {
  return led1Status;
}

void LEDModule::setLED2(bool on) {
  if (LED_2_PIN < 0) {
    logModule("LED2", "Not configured");
    return;
  }
  if (led2On == on && led2Status != LEDStatus::Blinking) {
    return;
  }
  led2On = on;
  led2Status = on ? LEDStatus::On : LEDStatus::Off;
  writeLed2(on);
  logModule("LED2", on ? "ON" : "OFF");
}

void LEDModule::setLED2Blinking(unsigned long intervalMs) {
  if (LED_2_PIN < 0) {
    logModule("LED2", "Not configured");
    return;
  }
  led2Status = LEDStatus::Blinking;
  led2BlinkIntervalMs = intervalMs;
  led2LastToggleMs = millis();
  logModule("LED2", "BLINKING (" + String(intervalMs) + "ms)");
}

bool LEDModule::isLED2On() const {
  return led2On;
}

LEDModule::LEDStatus LEDModule::getLED2Status() const {
  return led2Status;
}

void LEDModule::setAllLEDs(bool on) {
  setLED1(on);
  setLED2(on);
}

void LEDModule::stopAllBlinking() {
  if (led1Status == LEDStatus::Blinking) {
    setLED1(false);
  }
  if (led2Status == LEDStatus::Blinking) {
    setLED2(false);
  }
}
