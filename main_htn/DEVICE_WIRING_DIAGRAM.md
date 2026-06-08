# Device Wiring Diagram (ESP32)

Tai lieu nay tong hop so do noi day nhanh giua ESP32 va cac module.

## 1) So do khoi (Mermaid)

```mermaid
flowchart LR
  ESP32[ESP32 Dev Board]

  RC522[RFID RC522]
  DHT[DHT22]
  MQ2[MQ2 Gas Sensor]
  PIR[PIR Sensor]
  LDR[LDR Sensor]
  RAIN[Rain Sensor]
  LCD[LCD I2C 16x2]
  FAN[Fan Driver/PWM Input]
  RELAY[Relay Module]
  SERVO1[Servo Door]
  SERVO2[Servo Window]
  BUZZER[Buzzer]
  IR[IR Receiver]
  LED1[LED1 + R]
  LED2[LED2 + R]

  ESP32 -->|GPIO5/18/23/19/17| RC522
  ESP32 -->|GPIO4| DHT
  ESP32 -->|GPIO34| MQ2
  ESP32 -->|GPIO27| PIR
  ESP32 -->|GPIO36| LDR
  ESP32 -->|GPIO39| RAIN
  ESP32 -->|GPIO21/22| LCD
  ESP32 -->|GPIO16| FAN
  ESP32 -->|GPIO25| RELAY
  ESP32 -->|GPIO33| SERVO1
  ESP32 -->|GPIO32| SERVO2
  ESP32 -->|GPIO12| BUZZER
  ESP32 -->|GPIO15| IR
  ESP32 -->|GPIO14| LED1
  ESP32 -->|GPIO26| LED2
```

## 2) Bang noi day chi tiet

| Device       | Pin tren device         | ESP32 GPIO | Ghi chu                  |
| ------------ | ----------------------- | ---------- | ------------------------ |
| RC522        | SDA (SS/CS)             | GPIO5      | SPI SS                   |
| RC522        | SCK                     | GPIO18     | SPI CLK                  |
| RC522        | MOSI                    | GPIO23     | SPI MOSI                 |
| RC522        | MISO                    | GPIO19     | SPI MISO                 |
| RC522        | RST                     | GPIO17     | Reset RC522              |
| RC522        | 3.3V                    | 3V3        | Khong cap 5V             |
| RC522        | GND                     | GND        | Chung mass               |
| Servo Door   | Signal                  | GPIO33     | Cua chinh                |
| Servo Window | Signal                  | GPIO32     | Cua so                   |
| Fan Driver   | PWM In                  | GPIO16     | Dieu khien toc do        |
| DHT22        | DATA                    | GPIO4      | Nhiet do/do am           |
| MQ2          | AO                      | GPIO34     | Analog gas               |
| PIR          | OUT                     | GPIO27     | Motion detect            |
| LDR          | AO                      | GPIO36     | Analog light             |
| Rain         | AO                      | GPIO39     | Analog rain              |
| Relay        | IN                      | GPIO25     | Dieu khien relay         |
| Buzzer       | Signal                  | GPIO12     | Active/passive theo mach |
| IR Receiver  | OUT                     | GPIO15     | Remote control           |
| LCD I2C      | SDA                     | GPIO21     | I2C data                 |
| LCD I2C      | SCL                     | GPIO22     | I2C clock                |
| LED1         | Cathode/Anode theo mach | GPIO14     | Qua dien tro 220-330 ohm |
| LED2         | Cathode/Anode theo mach | GPIO26     | Qua dien tro 220-330 ohm |

## 3) Nguon va an toan

- RC522 bat buoc 3.3V.
- Servo va relay nen dung nguon rieng neu tai lon, nhung van phai chung GND voi ESP32.
- Day SPI (RC522) nen ngan, chac chan de tranh mat giao tiep.
- Neu cua so chay nguoc huong logic, doi `SERVO_WINDOW_INVERT_DIRECTION` trong `Config.h`.
