#include "IRRemoteModule.h"
#include <cstring>
#include "Config.h"
#include "Logger.h"

// Đưa thư viện vào file .cpp
#define DECODE_NEC // (Tùy chọn) Chỉ định giao thức để tiết kiệm bộ nhớ
#include <IRremote.hpp>

// IRremote (z3t0/IRremote) version
// Lưu ý: Đảm bảo bạn đang dùng thư viện IRremote (z3t0) thay vì IRremoteESP8266 
// vì cú pháp IrReceiver.begin là của bản z3t0.

IRRemoteModule::KeyEvent IRRemoteModule::mapLabelToEvent(const char* keyLabel) {
    if (keyLabel == nullptr) return KeyEvent::None;

    // Tối ưu: Chỉ so sánh ký tự đầu 'K' để lọc nhanh trước khi strcmp
    if (keyLabel[0] == 'K' && keyLabel[1] == 'E' && keyLabel[2] == 'Y') {
        if (strcmp(keyLabel, "KEY_1") == 0) return KeyEvent::Key1;
        if (strcmp(keyLabel, "KEY_2") == 0) return KeyEvent::Key2;
        if (strcmp(keyLabel, "KEY_3") == 0) return KeyEvent::Key3;
        if (strcmp(keyLabel, "KEY_4") == 0) return KeyEvent::Key4;
        if (strcmp(keyLabel, "KEY_5") == 0) return KeyEvent::Key5;
        if (strcmp(keyLabel, "KEY_6") == 0) return KeyEvent::Key6;
        if (strcmp(keyLabel, "KEY_7") == 0) return KeyEvent::Key7;
        if (strcmp(keyLabel, "KEY_8") == 0) return KeyEvent::Key8;
        if (strcmp(keyLabel, "KEY_9") == 0) return KeyEvent::Key9;
        if (strcmp(keyLabel, "KEY_0") == 0) return KeyEvent::Key0;
    }
    return KeyEvent::None;
}

void IRRemoteModule::begin() {
    // Sử dụng IR_RECEIVER_PIN từ Config.h
    IrReceiver.begin(IR_RECEIVER_PIN, DISABLE_LED_FEEDBACK);
    available = true;
    logModule("IR", "Receiver ready on GPIO " + String(IR_RECEIVER_PIN));
}

void IRRemoteModule::update() {
    if (!available || !IrReceiver.decode()) return;

    const auto& data = IrReceiver.decodedIRData;
    
    // 1. Lấy nhãn từ mã Command (đã có trong Config.h)
    const char* key = irCarMp3LabelFromCommand(data.command);
    
    // 2. Chuyển nhãn thành Event
    KeyEvent event = mapLabelToEvent(key);
    
    // 3. Xử lý Event nếu có (Bỏ qua mã Repeat nếu cần để tránh loạn phím)
    if (event != KeyEvent::None && !(data.flags & IRDATA_FLAGS_IS_REPEAT)) {
        pendingKeyEvent = event;
        hasPendingKeyEvent = true;
    }

    // 4. Xây dựng log message (Tối ưu hóa việc cộng chuỗi)
    String msg = "CARMP3 ";
    msg += (key != nullptr) ? key : "UNKNOWN";
    
    msg += " Proto=" + String(static_cast<uint16_t>(data.protocol));
    msg += " Cmd=0x" + String(data.command, HEX);

    if (data.flags & IRDATA_FLAGS_IS_REPEAT) {
        msg += " (REP)";
    }

    msg.toUpperCase();
    logModule("IR", msg);

    IrReceiver.resume(); // Quan trọng: Tiếp tục nhận tín hiệu tiếp theo
}

bool IRRemoteModule::consumeKeyEvent(KeyEvent& event) {
    if (!hasPendingKeyEvent) return false;

    event = pendingKeyEvent;
    pendingKeyEvent = KeyEvent::None;
    hasPendingKeyEvent = false;
    return true;
}