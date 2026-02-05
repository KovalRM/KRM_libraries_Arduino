#include <KRM.h>

// Приклад 4 енкодерів (A/B):
KRMEncoder en1(2, 3);
KRMEncoder en2(4, 5);
KRMEncoder en3(6, 7);
KRMEncoder en4(8, 9);

void setup() {
  Serial.begin(115200);

  en1.begin(true);
  en2.begin(true);
  en3.begin(true);
  en4.begin(true);

  // PCINT режим для ATmega328P
  if (!en1.attachPCINT328()) Serial.println("en1 PCINT328 failed");
  if (!en2.attachPCINT328()) Serial.println("en2 PCINT328 failed");
  if (!en3.attachPCINT328()) Serial.println("en3 PCINT328 failed");
  if (!en4.attachPCINT328()) Serial.println("en4 PCINT328 failed");
}

void loop() {
  static uint32_t t = 0;
  if (millis() - t >= 100) {
    t = millis();

    Serial.print("EN1: "); Serial.print(en1.getPosition());
    Serial.print("  EN2: "); Serial.print(en2.getPosition());
    Serial.print("  EN3: "); Serial.print(en3.getPosition());
    Serial.print("  EN4: "); Serial.println(en4.getPosition());
  }
}
