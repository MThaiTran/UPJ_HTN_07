#pragma once

#include <Arduino.h>
#include "Config.h"

class IRRemoteModule {
 public:
  // Mở rộng Enum để khớp với bộ phím trên Remote ARMP3
  enum class KeyEvent {
    None = 0,
    Key0,
    Key1,
    Key2,
    Key3,
    Key4,
    Key5,
    Key6,
    Key7,
    Key8,
    Key9,
    KeyStar, // Đại diện cho KEY_* hoặc phím chức năng tương đương
    KeyHash  // Đại diện cho KEY_# trong Config.h
  };

  void begin();
  void update();
  
  /**
   * @brief Kiểm tra và lấy sự kiện phím nhấn mới nhất.
   * @param event Biến để lưu trữ sự kiện lấy ra.
   * @return true nếu có sự kiện mới, false nếu không có.
   */
  bool consumeKeyEvent(KeyEvent& event);

 private:
  // Hàm tĩnh hỗ trợ ánh xạ nhãn chuỗi từ Config.h sang Enum
  static KeyEvent mapLabelToEvent(const char* keyLabel);

  bool available = false;
  bool hasPendingKeyEvent = false;
  KeyEvent pendingKeyEvent = KeyEvent::None;
};