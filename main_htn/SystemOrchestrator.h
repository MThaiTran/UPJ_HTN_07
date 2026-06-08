#pragma once

#include <Arduino.h>

#include "AppStateModule.h"
#include "BuzzerModule.h"
#include "ClimateModule.h"
#include "EnvironmentModule.h"
#include "FanModule.h"
#include "IRRemoteModule.h"
#include "LEDModule.h"
#include "RFIDModule.h"
#include "SafetyModule.h"
#include "ServoModule.h"

class SystemOrchestrator {
 public:
  void begin();
  void update(unsigned long nowMs);

 private:
    enum class Led2Mode {
      Auto = 0,
      ForceOn,
      ForceOff,
    };

    void handleIrControl(unsigned long nowMs);
    void handleIrKey1(unsigned long nowMs);
    void handleIrKey2(unsigned long nowMs);
    void handleIrKey3(unsigned long nowMs);
    void handleIrKey4(unsigned long nowMs);
    void handleIrKey5(unsigned long nowMs);
    void handleIrKey6(unsigned long nowMs);
    void handleIrKey7(unsigned long nowMs);
    void handleIrKey8(unsigned long nowMs);

  ClimateModule climateModule;
  EnvironmentModule environmentModule;
  ServoModule servoModule;
  SafetyModule safetyModule;
  BuzzerModule buzzerModule;
  RFIDModule rfidModule;
  IRRemoteModule irRemoteModule;
  FanModule fanModule;
  LEDModule ledModule;
  AppStateModule appStateModule{climateModule, rfidModule, safetyModule};
  bool led1ForcedOn = false;
  Led2Mode led2Mode = Led2Mode::Auto;
};
