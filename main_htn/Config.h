#pragma once

#include <stdint.h>

// =========================
// RFID Module (MFRC522)
// =========================
constexpr int RFID_SS_PIN = 5;
constexpr int RFID_SCK_PIN = 18;
constexpr int RFID_MOSI_PIN = 23;
constexpr int RFID_MISO_PIN = 19;
constexpr int RFID_RST_PIN = 17;
constexpr unsigned long RFID_STATUS_INTERVAL_MS = 1000;
constexpr unsigned long RFID_DOOR_OPEN_MS = 6000;
constexpr const char* RFID_ADMIN_UID = "1B:14:F5:06";
constexpr int RFID_MAX_ENROLLED_CARDS = 20;

// =========================
// Servo Module (door/window)
// =========================
constexpr int SERVO_1_PIN = 33;
constexpr int SERVO_2_PIN = 32;
constexpr int SERVO_PWM_FREQ = 50;
constexpr int SERVO_PWM_RES = 16;
constexpr int SERVO_PULSE_ON_US = 1200;
constexpr int SERVO_PULSE_OFF_US = 500;
constexpr bool SERVO_WINDOW_INVERT_DIRECTION = true;
// Legacy from old toggle-style servo workflow.
constexpr unsigned long SERVO_TOGGLE_INTERVAL_MS = 5000;

// =========================
// Fan Module (12V + button)
// =========================
constexpr int FAN_PIN = 16;
constexpr int PWM_FREQ = 1000;
constexpr int PWM_RES = 8;
constexpr int PWM_LOW = 77;    // 30%
constexpr int PWM_MED = 179;   // 70%
constexpr int PWM_HIGH = 230;  // 90%
constexpr float FAN_AUTO_TEMP_MIN_C = 25.0f;
constexpr float FAN_AUTO_TEMP_MAX_C = 40.0f;
constexpr int FAN_AUTO_PWM_MIN_PERCENT = 30;
constexpr int FAN_AUTO_PWM_MAX_PERCENT = 90;

// =========================
// Climate Module (DHT22 + LCD)
// =========================
constexpr int DHT_PIN = 4;
constexpr unsigned long DHT_SAMPLE_INTERVAL_MS = 2000;
constexpr int I2C_SDA_PIN = 21;
constexpr int I2C_SCL_PIN = 22;
constexpr int LCD_I2C_ADDR = 0x27;
constexpr int LCD_COLS = 16;
constexpr int LCD_ROWS = 2;
constexpr unsigned long LCD_STATUS_HOLD_MS = 2500;

// =========================
// Environment Module (LDR + Rain)
// =========================
constexpr int LIGHT_SENSOR_PIN = 36;  // LDR / VP
constexpr int RAIN_SENSOR_PIN = 39;   // Rain / VN
constexpr int LDR_BRIGHT_THRESHOLD_ADC = 2000;
constexpr int RAIN_WET_THRESHOLD_ADC = 3500;
constexpr unsigned long LIGHT_RAIN_SAMPLE_INTERVAL_MS = 1000;

// =========================
// Safety Module (Gas + PIR + Relay)
// =========================
constexpr int GAS_SENSOR_PIN = 34;
constexpr int GAS_THRESHOLD = 1500;  // 0..4095
constexpr unsigned long GAS_SAMPLE_INTERVAL_MS = 1000;

constexpr int PIR_PIN = 27;
constexpr unsigned long PIR_SAMPLE_INTERVAL_MS = 200;

constexpr int RELAY_PIN = 25;
constexpr bool RELAY_ACTIVE_LOW = false;

constexpr int LED_PIN = 14;
constexpr int LED_2_PIN = 26;
constexpr bool LED_2_ACTIVE_LOW = true;

// =========================
// Buzzer Module
// =========================

constexpr int BUZZER_PIN = 12;
constexpr int BUZZER_FREQ_LOW_HZ = 1200;
constexpr int BUZZER_FREQ_HIGH_HZ = 2200;
constexpr unsigned long BUZZER_SIREN_STEP_INTERVAL_MS = 25;
constexpr int BUZZER_SIREN_STEP_HZ = 45;
constexpr int BUZZER_WAILING_MIN_HZ = 900;
constexpr int BUZZER_WAILING_MAX_HZ = 2800;
constexpr unsigned long BUZZER_WAILING_STEP_INTERVAL_MS = 12;
constexpr int BUZZER_WAILING_STEP_HZ = 120;
constexpr int BUZZER_BEEP_FREQ_HZ = 1800;
constexpr unsigned long BUZZER_BEEP_MS = 70;

// Buzzer mode 1: welcome tone (door opened successfully)
constexpr int WELCOME_TONE_1_HZ = 1760;
constexpr int WELCOME_TONE_2_HZ = 1319;
constexpr unsigned long WELCOME_TONE_1_MS = 120;
constexpr unsigned long WELCOME_TONE_2_MS = 180;

constexpr int ACCESS_DENIED_BEEP_COUNT = 3;
constexpr unsigned long ACCESS_DENIED_BEEP_ON_MS = 90;
constexpr unsigned long ACCESS_DENIED_BEEP_OFF_MS = 120;

constexpr int HARD_RESET_BEEP_COUNT = 5;
constexpr unsigned long HARD_RESET_BEEP_ON_MS = 90;
constexpr unsigned long HARD_RESET_BEEP_OFF_MS = 120;

constexpr unsigned long ENROLL_REMINDER_INTERVAL_MS = 1000;
constexpr unsigned long ENROLL_REMINDER_BEEP_MS = 80;

// Buzzer mode 2: wailing tone (emergency)

// Buzzer mode 3: reset blink tone (enter RFID enroll mode)
constexpr int RFID_ENROLL_RESET_TONE_HZ = 1500;
constexpr unsigned long RFID_ENROLL_RESET_ON_MS = 70;
constexpr unsigned long RFID_ENROLL_RESET_OFF_MS = 70;
constexpr int RFID_ENROLL_RESET_BLINK_COUNT = 3;

// =========================
// IR Remote Module
// =========================
constexpr int IR_RECEIVER_PIN = 15;
constexpr int IR_BACKEND_IRREMOTE = 1;
constexpr int IR_BACKEND_ESP8266 = 2;
constexpr int IR_BACKEND = IR_BACKEND_ESP8266;
constexpr uint32_t IR_CARMP3_REPEAT_RAW = 0xFFFFFFFF;

struct IRCarMp3KeyMap {
  uint32_t rawCode;
  uint16_t commandCode;
  const char* label;
};

constexpr IRCarMp3KeyMap IR_CARMP3_KEY_MAP[] = {
    // Các phím chức năng (Dự đoán theo chuẩn CP2025)
    {0x000000, 0x45, "CH-"},       // Hoặc phím Power/Mute tùy mẫu
    {0x000000, 0x46, "CH"},
    {0x000000, 0x47, "CH+"},
    {0x000000, 0x44, "PREV"},
    {0x000000, 0x40, "NEXT"},
    {0x000000, 0x43, "PLAY/PAUSE"},
    {0x000000, 0x07, "VOL-"},
    {0x000000, 0x15, "VOL+"},
    {0x000000, 0x09, "EQ"},
    
    // Các phím số - ĐÃ KHỚP THEO LOG CỦA BẠN
    {0x000000, 0x16, "KEY_0"},
    {0x000000, 0x0D, "KEY_100+"},
    {0x000000, 0x19, "KEY_200+"},
    {0x000000, 0x0C, "KEY_1"},     // Log: CMD=0x0C
    {0x000000, 0x18, "KEY_2"},     // Log: CMD=0x18
    {0x000000, 0x5E, "KEY_3"},     // Log: CMD=0x5E
    {0x000000, 0x08, "KEY_4"},     // Log: CMD=0x08
    {0x000000, 0x1C, "KEY_5"},     // Log: CMD=0x1C
    {0x000000, 0x5A, "KEY_6"},     // Log: CMD=0x5A
    {0x000000, 0x42, "KEY_7"},     // Log: CMD=0x42
    {0x000000, 0x4A, "KEY_8"},     // Log: CMD=0x4A
    {0x000000, 0x52, "KEY_9"},     // Log: CMD=0x52
};

constexpr int IR_CARMP3_KEY_MAP_COUNT = sizeof(IR_CARMP3_KEY_MAP) / sizeof(IR_CARMP3_KEY_MAP[0]);

inline const char* irCarMp3LabelFromRaw(uint32_t rawCode) {
  for (int i = 0; i < IR_CARMP3_KEY_MAP_COUNT; ++i) {
    if (IR_CARMP3_KEY_MAP[i].rawCode == rawCode) {
      return IR_CARMP3_KEY_MAP[i].label;
    }
  }

  return nullptr;
}

inline const char* irCarMp3LabelFromCommand(uint16_t commandCode) {
  for (int i = 0; i < IR_CARMP3_KEY_MAP_COUNT; ++i) {
    if (IR_CARMP3_KEY_MAP[i].commandCode == commandCode) {
      return IR_CARMP3_KEY_MAP[i].label;
    }
  }

  return nullptr;
}

// =========================
// System Runtime
// =========================
constexpr int SERIAL_BAUD_RATE = 115200;
constexpr int MAIN_LOOP_DELAY_MS = 50;
