#include "Logger.h"

void logModule(const char* module, const String& message) {
  if (module == nullptr) {
    return;
  }

  Serial.print("[");
  Serial.print(module);
  Serial.print("] [");
  Serial.print(message);
  Serial.println("]");
}
