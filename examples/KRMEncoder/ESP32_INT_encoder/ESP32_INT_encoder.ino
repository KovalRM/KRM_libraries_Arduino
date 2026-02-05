#include <KRM.h>

KRMEncoder en1(32, 33); // A=GPIO32, B=GPIO33
KRMEncoder en2(25, 26); // A=GPIO25, B=GPIO26

void setup() {
  Serial.begin(115200);

  // На ESP32 INPUT_PULLUP доступний, але іноді краще зовнішні резистори
  en1.begin(true);
  en2.begin(true);

  if (!en1.attachESP32(32, CHANGE)) Serial.println("en1 attachESP32 failed");
  if (!en2.attachESP32(25, CHANGE)) Serial.println("en2 attachESP32 failed");
}

void loop() {
  static uint32_t t = 0;
  if (millis() - t >= 100) {
    t = millis();

    Serial.print("EN1: "); Serial.print(en1.getPosition());
    Serial.print("  EN2: "); Serial.println(en2.getPosition());
  }
}
