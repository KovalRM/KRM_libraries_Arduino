#include <KRM.h>

// На Mega2560 багато INT пінів.
// Наприклад, D2 — INT4, D3 — INT5, D18 — INT3, D19 — INT2, D20 — INT1, D21 — INT0
KRMEncoder en1(2, 3);      // A=2
KRMEncoder en2(18, 19);    // A=18
KRMEncoder en3(20, 21);    // A=20

void setup() {
  Serial.begin(115200);

  en1.begin(true);
  en2.begin(true);
  en3.begin(true);

  if (!en1.attachINT(2, CHANGE))   Serial.println("en1 attachINT failed");
  if (!en2.attachINT(18, CHANGE))  Serial.println("en2 attachINT failed");
  if (!en3.attachINT(20, CHANGE))  Serial.println("en3 attachINT failed");
}

void loop() {
  static uint32_t t = 0;
  if (millis() - t >= 100) {
    t = millis();

    Serial.print("EN1: "); Serial.print(en1.getPosition());
    Serial.print("  EN2: "); Serial.print(en2.getPosition());
    Serial.print("  EN3: "); Serial.println(en3.getPosition());
  }
}
