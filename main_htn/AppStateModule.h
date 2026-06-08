#pragma once

#include <Arduino.h>

class ClimateModule;
class RFIDModule;
class SafetyModule;

class AppStateModule {
 public:
  enum class SystemState {
    Default = 0,
    Emergency,
  };

  AppStateModule(ClimateModule& climate, RFIDModule& rfid, SafetyModule& safety);

  void update(unsigned long nowMs);
  bool isEmergency() const;
  SystemState getSystemState() const;

 private:
  void processSerialCommands(unsigned long nowMs);
  SystemState resolveSystemState() const;
  void applySystemState(SystemState state, unsigned long nowMs);

  ClimateModule& climateModule;
  RFIDModule& rfidModule;
  SafetyModule& safetyModule;
  SystemState systemState = SystemState::Default;
};
