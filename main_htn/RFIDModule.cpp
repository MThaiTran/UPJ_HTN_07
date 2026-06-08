#include "RFIDModule.h"

#include <Arduino.h>
#include <Preferences.h>
#include <stdio.h>

#include "Config.h"
#include "Logger.h"

namespace {
MFRC522 mfrc522(RFID_SS_PIN, RFID_RST_PIN);
constexpr unsigned long RFID_RECOVER_RETRY_MS = 3000;
constexpr const char* RFID_NVS_NAMESPACE = "rfid";
constexpr const char* RFID_NVS_COUNT_KEY = "count";

byte readMfrc522VersionWithCurrentSpi() {
  mfrc522.PCD_Init();
  return mfrc522.PCD_ReadRegister(MFRC522::VersionReg);
}

bool isValidMfrc522Version(byte version) {
  return version != 0x00 && version != 0xFF;
}

bool probeMfrc522RegisterRw() {
  const byte testValue = 0x55;
  byte original = mfrc522.PCD_ReadRegister(MFRC522::TxModeReg);
  mfrc522.PCD_WriteRegister(MFRC522::TxModeReg, testValue);
  byte echoed = mfrc522.PCD_ReadRegister(MFRC522::TxModeReg);
  mfrc522.PCD_WriteRegister(MFRC522::TxModeReg, original);
  return echoed == testValue;
}

void buildUidKey(int index, char* key, size_t keySize) {
  snprintf(key, keySize, "uid%d", index);
}
}

bool RFIDModule::isAdminUid(const String& uidHex) const {
  String adminUid = String(RFID_ADMIN_UID);
  adminUid.trim();
  adminUid.toUpperCase();
  return adminUid.length() > 0 && uidHex == adminUid;
}

bool RFIDModule::hasEnrolledUid(const String& uidHex) const {
  for (int i = 0; i < enrolledCardCount; ++i) {
    if (enrolledUids[i] == uidHex) {
      return true;
    }
  }

  return false;
}

bool RFIDModule::addEnrolledUid(const String& uidHex) {
  if (enrolledCardCount >= RFID_MAX_ENROLLED_CARDS) {
    return false;
  }

  enrolledUids[enrolledCardCount] = uidHex;
  enrolledCardCount += 1;

  if (!saveEnrolledUidsToNvs()) {
    enrolledCardCount -= 1;
    enrolledUids[enrolledCardCount] = "";
    logModule("RFID", "Enroll failed: cannot persist to NVS");
    return false;
  }

  return true;
}

bool RFIDModule::loadEnrolledUidsFromNvs() {
  enrolledCardCount = 0;

  Preferences prefs;
  if (!prefs.begin(RFID_NVS_NAMESPACE, false)) {
    logModule("RFID", "NVS open failed while loading card list");
    return false;
  }

  int storedCount = static_cast<int>(prefs.getUInt(RFID_NVS_COUNT_KEY, 0));
  if (storedCount < 0) {
    storedCount = 0;
  }

  if (storedCount > RFID_MAX_ENROLLED_CARDS) {
    logModule("RFID", "NVS card count out of range, clamping");
    storedCount = RFID_MAX_ENROLLED_CARDS;
  }

  for (int i = 0; i < storedCount; ++i) {
    char key[8] = {0};
    buildUidKey(i, key, sizeof(key));
    String uid = prefs.getString(key, "");
    uid.trim();
    uid.toUpperCase();

    if (uid.length() == 0 || isAdminUid(uid) || hasEnrolledUid(uid)) {
      continue;
    }

    enrolledUids[enrolledCardCount] = uid;
    enrolledCardCount += 1;
  }

  prefs.end();
  logModule("RFID", "Loaded " + String(enrolledCardCount) + " enrolled UID(s) from NVS");
  return true;
}

bool RFIDModule::saveEnrolledUidsToNvs() const {
  Preferences prefs;
  if (!prefs.begin(RFID_NVS_NAMESPACE, false)) {
    logModule("RFID", "NVS open failed while saving card list");
    return false;
  }

  bool ok = prefs.putUInt(RFID_NVS_COUNT_KEY, static_cast<uint32_t>(enrolledCardCount)) == sizeof(uint32_t);

  for (int i = 0; i < enrolledCardCount && ok; ++i) {
    char key[8] = {0};
    buildUidKey(i, key, sizeof(key));
    ok = prefs.putString(key, enrolledUids[i]) > 0;
  }

  for (int i = enrolledCardCount; i < RFID_MAX_ENROLLED_CARDS; ++i) {
    char key[8] = {0};
    buildUidKey(i, key, sizeof(key));
    prefs.remove(key);
  }

  prefs.end();

  if (!ok) {
    logModule("RFID", "NVS save failed for enrolled card list");
  }

  return ok;
}

bool RFIDModule::isAccessAllowed(const String& uidHex) const {
  if (isAdminUid(uidHex)) {
    return true;
  }

  String adminUid = String(RFID_ADMIN_UID);
  adminUid.trim();
  adminUid.toUpperCase();
  if (adminUid.length() > 0) {
    // Strict mode when admin is configured: non-admin must be enrolled.
    return hasEnrolledUid(uidHex);
  }

  if (enrolledCardCount == 0) {
    // Backward-compatible: before using enroll mode, keep current open behavior.
    return true;
  }

  return hasEnrolledUid(uidHex);
}

void RFIDModule::begin() {
  loadEnrolledUidsFromNvs();

  pinMode(RFID_SS_PIN, OUTPUT);
  digitalWrite(RFID_SS_PIN, HIGH);
  pinMode(RFID_RST_PIN, OUTPUT);
  digitalWrite(RFID_RST_PIN, HIGH);

  byte version = 0x00;

  SPI.begin(RFID_SCK_PIN, RFID_MISO_PIN, RFID_MOSI_PIN, RFID_SS_PIN);
  delay(20);
  version = readMfrc522VersionWithCurrentSpi();

  if (!isValidMfrc522Version(version)) {
    logModule("RFID", "Configured SPI pins failed, trying board default SPI mapping");
    SPI.end();
    delay(10);
    SPI.begin();
    delay(20);
    version = readMfrc522VersionWithCurrentSpi();
    if (isValidMfrc522Version(version)) {
      logModule("RFID", "Recovered using board default SPI pins");
    }
  }

  String adminUid = String(RFID_ADMIN_UID);
  adminUid.trim();
  adminUid.toUpperCase();

  Serial.print("[RFID] [MFRC522 ready. Version=0x");
  Serial.print(version, HEX);
  Serial.println("]");
  logModule("RFID", "Pins SS=" + String(RFID_SS_PIN) + ", SCK=" + String(RFID_SCK_PIN) +
                        ", MISO=" + String(RFID_MISO_PIN) + ", MOSI=" + String(RFID_MOSI_PIN) +
                        ", RST=" + String(RFID_RST_PIN));

  if (adminUid.length() > 0) {
    logModule("RFID", "Admin UID configured: " + adminUid);
  } else {
    logModule("RFID", "Admin UID is empty (open mode until enroll list is used)");
  }

  if (!isValidMfrc522Version(version)) {
    Serial.println("[RFID] [Warning: version read is invalid. Reader is offline, will retry init]");
    bool rwOk = probeMfrc522RegisterRw();
    if (rwOk) {
      logModule("RFID", "SPI register R/W probe passed but VersionReg invalid");
    } else {
      logModule("RFID", "SPI register R/W probe failed (bus/device issue)");
    }
    runtimeReady = false;
  } else {
    runtimeReady = true;
  }

  lastStatusMs = millis();
  lastRecoverAttemptMs = lastStatusMs;

  if (runtimeReady) {
    logModule("RFID", "Reader initialized");
  } else {
    logModule("RFID", "Reader disabled (not responding or wiring issue)");
  }
}

void RFIDModule::update(unsigned long nowMs) {
  if (!runtimeReady && (nowMs - lastRecoverAttemptMs >= RFID_RECOVER_RETRY_MS)) {
    byte version = readMfrc522VersionWithCurrentSpi();
    if (!isValidMfrc522Version(version)) {
      SPI.end();
      delay(10);
      SPI.begin();
      delay(20);
      version = readMfrc522VersionWithCurrentSpi();
    }

    if (isValidMfrc522Version(version)) {
      runtimeReady = true;
      logModule("RFID", "Reader recovered. Version=0x" + String(version, HEX));
    } else {
      bool rwOk = probeMfrc522RegisterRw();
      if (rwOk) {
        logModule("RFID", "Recovery probe: register R/W ok but VersionReg invalid");
      } else {
        logModule("RFID", "Recovery probe: register R/W failed");
      }
      logModule("RFID", "Reader still offline (Version=0x" + String(version, HEX) + ")");
    }
    lastRecoverAttemptMs = nowMs;
  }

  if (!runtimeReady) {
    if (nowMs - lastStatusMs >= RFID_STATUS_INTERVAL_MS) {
      logModule("RFID", "Disabled (check 3.3V, GND, SCK/MISO/MOSI/SS/RST wiring)");
      lastStatusMs = nowMs;
    }
    return;
  }

  if (runtimeReady && (nowMs - lastStatusMs >= 200)) {
    // logModule("RFID", "Polling...");
  }

  String uid;
  if (readCardUid(uid)) {
    logModule("RFID", "Scanned UID: " + uid);

    if (modeState == ModeState::Enroll) {
      if (isAdminUid(uid)) {
        logModule("RFID", "Admin card scanned (not stored)");
      } else if (hasEnrolledUid(uid)) {
        logModule("RFID", "Card already enrolled: " + uid);
      } else if (addEnrolledUid(uid)) {
        logModule("RFID", "Card enrolled: " + uid);
        pendingEnrollSuccessUid = uid;
        hasPendingEnrollSuccess = true;
      } else {
        logModule("RFID", "Enroll failed: storage full");
      }
    } else if (isAccessAllowed(uid)) {
      logModule("RFID", "Card UID: " + uid);
      pendingUid = uid;
      hasPendingCard = true;
    } else {
      logModule("RFID", "ACCESS DENIED UID: " + uid);
      pendingAccessDeniedUid = uid;
      hasPendingAccessDenied = true;
    }
  }

  if (nowMs - lastStatusMs >= RFID_STATUS_INTERVAL_MS) {
    if (runtimeReady) {
      // logModule("RFID", "Scanning...");
    } else {
      logModule("RFID", "Disabled");
    }
    lastStatusMs = nowMs;
  }
}

bool RFIDModule::readCardUid(String& uidHex) {
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return false;
  }

  Serial.println("[RFID] [Card detected]");

  bool uidReadOk = false;
  constexpr int kUidReadRetries = 3;
  for (int attempt = 1; attempt <= kUidReadRetries; ++attempt) {
    if (mfrc522.PICC_ReadCardSerial()) {
      uidReadOk = true;
      break;
    }

    delay(5);
  }

  if (!uidReadOk) {
    Serial.println("[RFID] [Card present but UID read failed after retries]");
    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
    return false;
  }

  uidHex = "";
  for (byte i = 0; i < mfrc522.uid.size; ++i) {
    if (i > 0) {
      uidHex += ":";
    }
    if (mfrc522.uid.uidByte[i] < 0x10) {
      uidHex += "0";
    }
    uidHex += String(mfrc522.uid.uidByte[i], HEX);
  }

  uidHex.toUpperCase();
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
  return true;
}

bool RFIDModule::isAvailable() const {
  return runtimeReady;
}

bool RFIDModule::consumeCardUid(String& uidHex) {
  if (!hasPendingCard) {
    return false;
  }

  uidHex = pendingUid;
  hasPendingCard = false;
  pendingUid = "";
  return true;
}

bool RFIDModule::consumeEnrollSuccessUid(String& uidHex) {
  if (!hasPendingEnrollSuccess) {
    return false;
  }

  uidHex = pendingEnrollSuccessUid;
  hasPendingEnrollSuccess = false;
  pendingEnrollSuccessUid = "";
  return true;
}

bool RFIDModule::consumeAccessDeniedUid(String& uidHex) {
  if (!hasPendingAccessDenied) {
    return false;
  }

  uidHex = pendingAccessDeniedUid;
  hasPendingAccessDenied = false;
  pendingAccessDeniedUid = "";
  return true;
}

void RFIDModule::setEnrollMode(bool enabled) {
  ModeState nextState = enabled ? ModeState::Enroll : ModeState::Idle;
  if (modeState == nextState) {
    return;
  }

  modeState = nextState;
  if (modeState == ModeState::Enroll) {
    enrollModeEntered = true;
    logModule("RFID", "ENTER ENROLL MODE");
  } else {
    logModule("RFID", "EXIT ENROLL MODE");
  }
}

bool RFIDModule::isEnrollMode() const {
  return modeState == ModeState::Enroll;
}

RFIDModule::ModeState RFIDModule::getModeState() const {
  return modeState;
}

bool RFIDModule::consumeEnrollModeEntered() {
  if (!enrollModeEntered) {
    return false;
  }

  enrollModeEntered = false;
  return true;
}

void RFIDModule::hardResetCardsExceptAdmin() {
  for (int i = 0; i < enrolledCardCount; ++i) {
    enrolledUids[i] = "";
  }
  enrolledCardCount = 0;
  if (!saveEnrolledUidsToNvs()) {
    logModule("RFID", "Hard reset warning: failed to persist empty card list");
    return;
  }
  logModule("RFID", "Hard reset done: all enrolled cards removed (admin preserved)");
}

int RFIDModule::getEnrolledCardCount() const {
  return enrolledCardCount;
}
