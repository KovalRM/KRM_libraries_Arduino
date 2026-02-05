#include "KRM.h"

// DRV8833
#define L_IN1 5
#define L_IN2 6
#define R_IN1 9
#define R_IN2 10

// Джойстик
#define JOY_X A0   // газ
#define JOY_Y A1   // руль

void setup() {
  pinMode(L_IN1, OUTPUT);
  pinMode(L_IN2, OUTPUT);
  pinMode(R_IN1, OUTPUT);
  pinMode(R_IN2, OUTPUT);
}

void loop() {
  // 1 Зчитуємо джойстик. Передаємо в міксер (значення з джойстика)
                /// x - значення з джойстику / 0 та 480 діапазон для руху назад де 0-максимум назад, а 480-зупинитися
                /// 540 та 1023 діапазон для руху назад де 540-нінімальний газ, а 1024-максимальний газ
  Accelerator(analogRead(JOY_X), 0, 480, 540, 1023);   
  Control(analogRead(JOY_Y), 0, 480, 540, 1023);

  // 2 Отримуємо потужність
  int leftPower  = LeftPower(60, 255);
  int rightPower = RightPower(60, 255);

  // 3 ЛІВИЙ МОТОР
  if (LeftReverse()) {                 // якщо назад
    analogWrite(L_IN1, 0);
    analogWrite(L_IN2, leftPower);
  } else {                             // якщо вперед
    analogWrite(L_IN1, leftPower);
    analogWrite(L_IN2, 0);
  }

  // 4 ПРАВИЙ МОТОР
  if (RightReverse()) {                // якщо назад
    analogWrite(R_IN1, 0);
    analogWrite(R_IN2, rightPower);
  } else {                             // якщо вперед
    analogWrite(R_IN1, rightPower);
    analogWrite(R_IN2, 0);
  }

  delay(20); // трохи сповільнюємо цикл
}
