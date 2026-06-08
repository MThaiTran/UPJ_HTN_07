#pragma once

#include <Arduino.h>
#include "Config.h"

class ClimateModule {
 public:
  void begin();
  void update(unsigned long nowMs);
  float getLastTemperature() const;
  float getLastHumidity() const;
  bool hasValidReading() const;
  void showStatusMessage(const String& message, unsigned long nowMs, unsigned long holdMs = LCD_STATUS_HOLD_MS);

 private:
  bool probeLcd();
  bool readDhtStable(float& temperature, float& humidity);
  void initDisplay();
  void updateDisplay(float temperature, float humidity, unsigned long nowMs);
  static String fitLcdLine(const String& value);

  bool lcdAvailable = false;
  float lastGoodTemperature = NAN;
  float lastGoodHumidity = NAN;
  unsigned long lastDhtSampleMs = 0;
  String statusLine = "";
  unsigned long statusUntilMs = 0;
};
