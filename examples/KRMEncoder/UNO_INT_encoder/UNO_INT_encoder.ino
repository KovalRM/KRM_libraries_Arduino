#include <KRM.h>

KRMEncoder en1(2, 3); // A=2 (INT0), B=3 (INT1)

void setup() {
  Serial.begin(115200);

  en1.begin(true);

  // INT на піні A (D2). CHANGE — реагує на фронти/спади
  if (!en1.attachINT(2, CHANGE)) {
    Serial.println("attachINT failed (UNO supports INT only on D2/D3)");
  }
}

void loop() {
  static uint32_t t = 0;
  if (millis() - t >= 100) {
    t = millis();
    Serial.print("EN1: ");
    Serial.println(en1.getPosition());
  }
}
