#include "SystemOrchestrator.h"

#include "Config.h"
#include "Logger.h"

void SystemOrchestrator::begin() {
  servoModule.begin();
  climateModule.begin();
  environmentModule.begin();
  safetyModule.begin();
  buzzerModule.begin();
  rfidModule.begin();
  irRemoteModule.begin();
  fanModule.begin();
  ledModule.begin();
}

void SystemOrchestrator::handleIrKey1(unsigned long nowMs) {
    servoModule.toggleManualDoor(); // Đổi trạng thái đóng/mở
    bool isManual = servoModule.isDoorOpen(); // Kiểm tra trạng thái sau khi toggle
    
    climateModule.showStatusMessage(isManual ? "DOOR: HOLD OPEN" : "DOOR: AUTO", nowMs);
    logModule("IR", isManual ? "Action KEY_1: Manual hold open" : "Action KEY_1: Return to Auto/Closed");
}

void SystemOrchestrator::handleIrKey2(unsigned long nowMs) {
    servoModule.toggleManualWindow(); // Chuyển sang dùng Toggle
    bool isOpen = servoModule.isWindowOpen();
    climateModule.showStatusMessage(isOpen ? "WIN: MANUAL OPEN" : "WIN: AUTO/CLOSE", nowMs);
    logModule("IR", "Action KEY_2: Toggle Window");
}

void SystemOrchestrator::handleIrKey3(unsigned long nowMs) {
  led1ForcedOn = !led1ForcedOn;
  climateModule.showStatusMessage(led1ForcedOn ? "IR: LED1 ON" : "IR: LED1 AUTO", nowMs);
  logModule("IR", led1ForcedOn ? "Action KEY_3: LED1 forced ON" : "Action KEY_3: LED1 auto mode");
}

void SystemOrchestrator::handleIrKey4(unsigned long nowMs) {
  if (LED_2_PIN < 0) {
    climateModule.showStatusMessage("IR: LED2 NOT WIRE", nowMs);
    logModule("IR", "Action KEY_4: LED2 pin not configured");
    return;
  }

  switch (led2Mode) {
    case Led2Mode::Auto:
      led2Mode = Led2Mode::ForceOn;
      climateModule.showStatusMessage("IR: LED2 ON", nowMs);
      logModule("IR", "Action KEY_4: LED2 forced ON");
      break;
    case Led2Mode::ForceOn:
      led2Mode = Led2Mode::ForceOff;
      climateModule.showStatusMessage("IR: LED2 OFF", nowMs);
      logModule("IR", "Action KEY_4: LED2 forced OFF");
      break;
    case Led2Mode::ForceOff:
    default:
      led2Mode = Led2Mode::Auto;
      climateModule.showStatusMessage("IR: LED2 AUTO", nowMs);
      logModule("IR", "Action KEY_4: LED2 auto by LDR");
      break;
  }
}

void SystemOrchestrator::handleIrKey5(unsigned long nowMs) {
    fanModule.cycleMode();
    const char* label = fanModule.getModeLabel();
    
    climateModule.showStatusMessage(label, nowMs);
    logModule("IR", "Fan Mode Changed: " + String(label));
    
    // Thêm âm thanh phản hồi: Phím chức năng kêu 1 tiếng bíp ngắn
    // buzzerModule.triggerBeep(); 
}

void SystemOrchestrator::handleIrKey6(unsigned long nowMs) {
  safetyModule.toggleGasMonitoringEnabled();
  bool enabled = safetyModule.isGasMonitoringEnabled();
  climateModule.showStatusMessage(enabled ? "MQ2 ENABLED" : "MQ2 DISABLED", nowMs);
  logModule("IR", enabled ? "Action KEY_6: MQ2 enabled" : "Action KEY_6: MQ2 disabled");
}

void SystemOrchestrator::handleIrKey7(unsigned long nowMs) {
  bool enableEnroll = !rfidModule.isEnrollMode();
  rfidModule.setEnrollMode(enableEnroll);
  if (enableEnroll) {
    climateModule.showStatusMessage("RFID ENROLL MODE", nowMs);
  } else {
    climateModule.showStatusMessage("RFID ENROLL EXIT", nowMs);
  }
  logModule("IR", enableEnroll ? "Action KEY_7: enter enroll mode" : "Action KEY_7: exit enroll mode");
}

void SystemOrchestrator::handleIrKey8(unsigned long nowMs) {
  rfidModule.hardResetCardsExceptAdmin();
  buzzerModule.triggerHardReset();
  climateModule.showStatusMessage("RFID HARD RESET", nowMs);
  logModule("IR", "Action KEY_8: hard reset cards except admin");
}

void SystemOrchestrator::handleIrControl(unsigned long nowMs) {
  IRRemoteModule::KeyEvent event = IRRemoteModule::KeyEvent::None;
  if (!irRemoteModule.consumeKeyEvent(event)) {
    return;
  }

  switch (event) {
    case IRRemoteModule::KeyEvent::Key1:
      buzzerModule.triggerBeep();
      handleIrKey1(nowMs);
      break;
    case IRRemoteModule::KeyEvent::Key2:
      buzzerModule.triggerBeep();
      handleIrKey2(nowMs);
      break;
    case IRRemoteModule::KeyEvent::Key3:
      buzzerModule.triggerBeep();
      handleIrKey3(nowMs);
      break;
    case IRRemoteModule::KeyEvent::Key4:
      buzzerModule.triggerBeep();
      handleIrKey4(nowMs);
      break;
    case IRRemoteModule::KeyEvent::Key5:
      buzzerModule.triggerBeep();
      handleIrKey5(nowMs);
      break;
    case IRRemoteModule::KeyEvent::Key6:
      buzzerModule.triggerBeep();
      handleIrKey6(nowMs);
      break;
    case IRRemoteModule::KeyEvent::Key7:
      buzzerModule.triggerBeep();
      handleIrKey7(nowMs);
      break;
    case IRRemoteModule::KeyEvent::Key8:
      handleIrKey8(nowMs);
      break;
    default:
      break;
  }
}

void SystemOrchestrator::update(unsigned long nowMs) {
  climateModule.update(nowMs);
  environmentModule.update(nowMs);
  safetyModule.update(nowMs);
  appStateModule.update(nowMs);
  rfidModule.update(nowMs);
  irRemoteModule.update();
  handleIrControl(nowMs);
  ledModule.update(nowMs);

  buzzerModule.setEnrollReminderEnabled(rfidModule.isEnrollMode());

  bool emergencyActive = appStateModule.isEmergency();
  bool isRaining = environmentModule.isRaining(); 

  // Restore fan runtime control: apply mode + temperature + emergency override.
  fanModule.update(nowMs, climateModule.getLastTemperature(), emergencyActive);

  servoModule.setEmergencyOpenAll(emergencyActive);
  
  // XÓA DÒNG NÀY: servoModule.setWindowOpen(!isRaining); <--- THỦ PHẠM GÂY LỖI
  
  // Chỉ gọi hàm update và truyền trạng thái mưa vào
  servoModule.update(nowMs, isRaining);

  // 3. Xử lý RFID
  String uid;
  if (rfidModule.consumeCardUid(uid)) {
    servoModule.requestDoorOpen(nowMs, RFID_DOOR_OPEN_MS);
    buzzerModule.triggerWelcome();
    climateModule.showStatusMessage("WELCOME", nowMs);
  }

  String enrolledUid;
  if (rfidModule.consumeEnrollSuccessUid(enrolledUid)) {
    buzzerModule.triggerWelcome();
    climateModule.showStatusMessage("RFID ENROLLED", nowMs);
  }

  String deniedUid;
  if (rfidModule.consumeAccessDeniedUid(deniedUid)) {
    buzzerModule.triggerAccessDenied();
    climateModule.showStatusMessage("RFID DENIED", nowMs);
  }

  // 4. Các logic khác (Buzzer, LED)
  buzzerModule.update(nowMs, emergencyActive);

  bool motionDetected = safetyModule.getMotionState() == SafetyModule::MotionState::MotionDetected;
  bool darkEnv = environmentModule.getLightState() == EnvironmentModule::LightState::Dark;
  
  // LED 1: ưu tiên cưỡng ép ON, còn lại theo PIR
  if (led1ForcedOn) {
    ledModule.setLED1(true);
  } else if (motionDetected) {
    ledModule.setLED1(true);
  } else {
    ledModule.setLED1(false);
  }

  // LED 2: hỗ trợ ON/OFF/AUTO (AUTO theo LDR)
  switch (led2Mode) {
    case Led2Mode::ForceOn:
      ledModule.setLED2(true);
      break;
    case Led2Mode::ForceOff:
      ledModule.setLED2(false);
      break;
    case Led2Mode::Auto:
    default:
      ledModule.setLED2(darkEnv);
      break;
  }
}