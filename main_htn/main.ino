#include "Config.h"
#include "Logger.h"
#include "SystemOrchestrator.h"

namespace {
SystemOrchestrator app;
}

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  delay(300);
  logModule("SYSTEM", "REAL HW TEST MODE");
  app.begin();
}

void loop() {
  unsigned long now = millis();
  app.update(now);

  delay(MAIN_LOOP_DELAY_MS);
}