#include <KRM.h>

const uint8_t LED1 = 4;
const uint8_t LED2 = 5;
const uint8_t LED3 = 6;

// ===== callbacks =====
void blinkLed1() {
  static bool s = false;
  digitalWrite(LED1, s = !s);
}

void blinkLed2() {
  static bool s = false;
  digitalWrite(LED2, s = !s);
}

void blinkLed3() {
  static bool s = false;
  digitalWrite(LED3, s = !s);
}

// ===== tasks =====
KRMTask tLed1(blinkLed1, 200);   // 200 мс
KRMTask tLed2(blinkLed2, 500);   // 500 мс
KRMTask tLed3(blinkLed3, 1000);  // 1 секунда

void setup() {
  // --- Налаштування пінів ---
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);

  // --- Можливі керування задачами (приклади) ---
  // tLed1.pause();            // призупинити задачу
  // tLed1.resume();           // відновити виконання
  // tLed1.setInterval(100);   // змінити інтервал (мс)
  // tLed1.restart();          // скинути таймер (почати відлік заново)
  // tLed1.runNow();           // виконати callback негайно
  // tLed1.runIfReady();       // виконати, якщо інтервал вже минув

  // --- Увага ---
  // Всі KRMTask автоматично реєструються у KRMTaskManager
  // В loop() достатньо одного виклику KRMTaskManager::tick()
}

void loop() {
  // Один тік для всіх задач
  KRMTaskManager::tick();
}
