#include <KRM.h>

// Приклад пінів (можна змінювати).
// Головне: щоб піни підтримували PCINT на Mega (не всі піни однаково).
KRMEncoder en1(10, 11);
KRMEncoder en2(12, 13);

void setup() {
  Serial.begin(115200);

  en1.begin(true);
  en2.begin(true);

  if (!en1.attachPCINT2560()) Serial.println("en1 PCINT2560 failed");
  if (!en2.attachPCINT2560()) Serial.println("en2 PCINT2560 failed");
}

void loop() {
  static uint32_t t = 0;
  if (millis() - t >= 100) {
    t = millis();

    Serial.print("EN1: "); Serial.print(en1.getPosition());
    Serial.print("  EN2: "); Serial.println(en2.getPosition());
  }
}
