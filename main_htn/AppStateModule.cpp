#include "AppStateModule.h"

#include "ClimateModule.h"
#include "RFIDModule.h"
#include "SafetyModule.h"

AppStateModule::AppStateModule(ClimateModule& climate, RFIDModule& rfid, SafetyModule& safety)
    : climateModule(climate), rfidModule(rfid), safetyModule(safety) {}

void AppStateModule::processSerialCommands(unsigned long nowMs) {
  if (Serial.available() <= 0) {
    return;
  }

  char cmd = static_cast<char>(Serial.read());
  if (cmd == 'N' || cmd == 'n') {
    rfidModule.setEnrollMode(true);
    climateModule.showStatusMessage("RFID ENROLL MODE", nowMs);
    return;
  }

  if (cmd == 'X' || cmd == 'x') {
    rfidModule.setEnrollMode(false);
    climateModule.showStatusMessage("RFID ENROLL EXIT", nowMs);
  }
}

AppStateModule::SystemState AppStateModule::resolveSystemState() const {
  return safetyModule.getSafetyState() == SafetyModule::SafetyState::Emergency ? SystemState::Emergency
                                                                                : SystemState::Default;
}

void AppStateModule::applySystemState(SystemState state, unsigned long nowMs) {
  if (state == SystemState::Emergency) {
    climateModule.showStatusMessage("EMERGENCY MODE", nowMs);
  }
}

void AppStateModule::update(unsigned long nowMs) {
  processSerialCommands(nowMs);
  systemState = resolveSystemState();
  applySystemState(systemState, nowMs);
}

bool AppStateModule::isEmergency() const {
  return systemState == SystemState::Emergency;
}

AppStateModule::SystemState AppStateModule::getSystemState() const {
  return systemState;
}
