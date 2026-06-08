#include "ClimateModule.h"

#include "Config.h"
#include "Logger.h"
#include <DHT.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>

namespace {
DHT dht(DHT_PIN, DHT22);
LiquidCrystal_I2C lcd(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);
}

bool ClimateModule::probeLcd() {
  Wire.beginTransmission(LCD_I2C_ADDR);
  return Wire.endTransmission() == 0;
}

bool ClimateModule::readDhtStable(float& temperature, float& humidity) {
  for (int attempt = 0; attempt < 3; ++attempt) {
    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (!isnan(t) && !isnan(h)) {
      temperature = t;
      humidity = h;
      lastGoodTemperature = t;
      lastGoodHumidity = h;
      return true;
    }

    delay(250);
  }

  if (!isnan(lastGoodTemperature) && !isnan(lastGoodHumidity)) {
    temperature = lastGoodTemperature;
    humidity = lastGoodHumidity;
  } else {
    temperature = NAN;
    humidity = NAN;
  }

  return false;
}

void ClimateModule::initDisplay() {
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  Wire.setTimeOut(50);

  lcdAvailable = probeLcd();
  if (!lcdAvailable) {
    logModule("LCD", "I2C not found or bus error. Disabled.");
    return;
  }

  lcd.init();
  lcd.backlight();
  lcd.clear();
}

String ClimateModule::fitLcdLine(const String& value) {
  String out = value;
  if (out.length() > LCD_COLS) {
    out = out.substring(0, LCD_COLS);
  }

  while (out.length() < LCD_COLS) {
    out += " ";
  }

  return out;
}

void ClimateModule::updateDisplay(float temperature, float humidity, unsigned long nowMs) {
  if (!lcdAvailable) {
    return;
  }

  lcd.setCursor(0, 0);
  if (isnan(temperature) || isnan(humidity)) {
    lcd.print("SENSOR ERROR!   ");
  } else {
    lcd.print("T:");
    lcd.print(temperature, 1);
    lcd.print(" H:");
    lcd.print(humidity, 1);
    lcd.print("   ");
  }

  lcd.setCursor(0, 1);
  if (nowMs < statusUntilMs) {
    lcd.print(fitLcdLine(statusLine));
  } else {
    lcd.print("SYSTEM READY     ");
  }
}

void ClimateModule::begin() {
  dht.begin();
  delay(2000);
  initDisplay();
  lastDhtSampleMs = millis();

  if (lcdAvailable) {
    logModule("LCD", "Ready");
  }
}

void ClimateModule::update(unsigned long nowMs) {
  if (nowMs - lastDhtSampleMs < DHT_SAMPLE_INTERVAL_MS) {
    if (lcdAvailable && nowMs < statusUntilMs) {
      updateDisplay(lastGoodTemperature, lastGoodHumidity, nowMs);
    }
    return;
  }

  float humidity = NAN;
  float temperature = NAN;
  bool dhtOk = readDhtStable(temperature, humidity);

  if (!dhtOk) {
    // logModule("DHT22", "Read failed");
  } else {
    String dhtMsg = "T=" + String(temperature, 1) + "C H=" + String(humidity, 1) + "%";
    // logModule("DHT22", dhtMsg);
  }

  updateDisplay(temperature, humidity, nowMs);
  lastDhtSampleMs = nowMs;
}

float ClimateModule::getLastTemperature() const {
  return lastGoodTemperature;
}

float ClimateModule::getLastHumidity() const {
  return lastGoodHumidity;
}

bool ClimateModule::hasValidReading() const {
  return !isnan(lastGoodTemperature) && !isnan(lastGoodHumidity);
}

void ClimateModule::showStatusMessage(const String& message, unsigned long nowMs, unsigned long holdMs) {
  statusLine = message;
  statusUntilMs = nowMs + holdMs;
  updateDisplay(lastGoodTemperature, lastGoodHumidity, nowMs);
}
