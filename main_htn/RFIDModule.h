#pragma once

#include <Arduino.h>
#include <MFRC522.h>
#include <SPI.h>

#include "Config.h"

class RFIDModule {
 public:
  enum class ModeState {
    Idle = 0,
    Enroll,
  };

  void begin();
  void update(unsigned long nowMs);
  bool consumeCardUid(String& uidHex);
  bool consumeEnrollSuccessUid(String& uidHex);
  bool consumeAccessDeniedUid(String& uidHex);
  bool isAvailable() const;
  void setEnrollMode(bool enabled);
  bool isEnrollMode() const;
  ModeState getModeState() const;
  bool consumeEnrollModeEntered();
  void hardResetCardsExceptAdmin();
  int getEnrolledCardCount() const;

 private:
  bool isAdminUid(const String& uidHex) const;
  bool hasEnrolledUid(const String& uidHex) const;
  bool addEnrolledUid(const String& uidHex);
  bool loadEnrolledUidsFromNvs();
  bool saveEnrolledUidsToNvs() const;
  bool isAccessAllowed(const String& uidHex) const;
  bool readCardUid(String& uidHex);
  unsigned long lastStatusMs = 0;
  unsigned long lastRecoverAttemptMs = 0;
  bool hasPendingCard = false;
  String pendingUid = "";
  bool hasPendingEnrollSuccess = false;
  String pendingEnrollSuccessUid = "";
  bool hasPendingAccessDenied = false;
  String pendingAccessDeniedUid = "";
  ModeState modeState = ModeState::Idle;
  bool enrollModeEntered = false;
  bool runtimeReady = false;
  String enrolledUids[RFID_MAX_ENROLLED_CARDS];
  int enrolledCardCount = 0;
};
