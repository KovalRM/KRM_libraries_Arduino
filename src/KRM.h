/*

*/

#pragma once
#include <Arduino.h>

////////////////////////////////////////////Розширені можливості map()///////////////////////////////////

// Fmap — float map: як map(), але для дробових чисел
// x — вхідне значення в діапазоні [in_min .. in_max]
// повертає значення в діапазоні [out_min .. out_max]
float Fmap(float x, float in_min, float in_max, float out_min, float out_max);

// Smap — safe map: як Arduino map() (цілі), але результат не виходить за межі out_min..out_max
long Smap(long x, long in_min, long in_max, long out_min, long out_max);

// SFmap — clamped float map: як Fmap(), але результат обрізається в межах out_min..out_max
float SFmap(float x, float in_min, float in_max, float out_min, float out_max);


/////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////Логіка керування танковою схемою///////////////////////////////
// ===== Глобальний стан (доступний будь-коли) =====
extern volatile int TD_rawX;          // // сирий газ (raw throttle)
extern volatile int TD_rawY;          // // сирий руль (raw steering)

extern volatile int TD_xPermille;     // // газ -1000..1000 (throttle permille)
extern volatile int TD_yPermille;     // // руль -1000..1000 (steering permille)

extern volatile int TD_leftPermille;  // // ліве колесо -1000..1000 (left mix)
extern volatile int TD_rightPermille; // // праве колесо -1000..1000 (right mix)

// ===== 2 функції, які запускають обчислення =====
void Accelerator(int input, int minBack, int deadBack, int deadFwd, int maxFwd);
void Control(int input, int minLeft, int deadLeft, int deadRight, int maxRight);

// ===== 6 функцій, які повертають значення =====
// minValue — значення при 1‰ (щоб прибрати “мертвий” діапазон двигуна)
// maxValue — значення при 1000‰
int  LeftPower(int minValue=50, int maxValue=255);
int  RightPower(int minValue=50, int maxValue=255);

uint8_t LeftStop();
uint8_t RightStop();

uint8_t LeftReverse();
uint8_t RightReverse();

/////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////Робота з закдачами millis()////////////////////////////////////

// ===================== KRMTask =====================

class KRMTask {
public:
  using TaskCallback = void (*)();

  KRMTask(TaskCallback cb, uint32_t intervalMs);

  void setInterval(uint32_t ms);
  uint32_t getInterval() const;

  void pause();
  void resume();
  bool isPaused() const;

  void restart();
  void runNow();
  void runIfReady();

private:
  friend class KRMTaskManager;

  void tickInternal(uint32_t now);

  TaskCallback _callback = nullptr;
  uint32_t _interval = 0;
  uint32_t _lastRun = 0;
  bool _paused = false;
};

// ===================== KRMTaskManager =====================

class KRMTaskManager {
public:
  static void tick();

private:
  friend class KRMTask;        
  static bool add(KRMTask* task);

  static const uint8_t MAX_TASKS = 10;
  static KRMTask* _tasks[MAX_TASKS];
  static uint8_t _count;
};



/////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////Робота з енкодерами////////////////////////////////////////////

// ATmega328P / AVR_ATmega2560 / ESP32

// KRMEncoder — інкрементальний енкодер (A/B) через таблицю переходів
class KRMEncoder {
public:
  KRMEncoder(uint8_t pinA, uint8_t pinB);

  void begin(bool pullups = true);

  // ====== INT (attachInterrupt) ======
  // interruptPin: на який пін вішаємо INT (зазвичай pinA)
  // mode: CHANGE / RISING / FALLING
  bool attachINT(uint8_t interruptPin, int mode = CHANGE);
  void detachINT();

  // ====== PCINT (AVR) ======
  // Окремі функції під чіпи, як ти просиш
  bool attachPCINT328();   // тільки __AVR_ATmega328P__
  bool attachPCINT2560();  // тільки __AVR_ATmega2560__
  

  // ====== ESP32 ======
  bool attachESP32(uint8_t interruptPin, int mode = CHANGE); // зазвичай pinA

  // ====== API ======
  long getPosition();
  void setPosition(long v);
  void reset();

  // (опційно) швидке читання без атомарності (якщо ти сам контролюєш)
  volatile long* rawPositionPtr() { return &_pos; }

  // викликається з ISR (внутрішньо)
  void handleISR();

private:
  uint8_t _pinA, _pinB;

  volatile long _pos = 0;
  volatile uint8_t _prevState = 0;

  // швидке читання пінів (універсально для AVR/ESP32)
  inline uint8_t readAB() const;

  // ====== INT dispatcher ======
  static const uint8_t MAX_INT_SLOTS = 8;
  static KRMEncoder* _intSlots[MAX_INT_SLOTS];
  static uint8_t _intSlotCount;

  int8_t _intSlot = -1;
  int _attachedIntNum = -1;
  uint8_t _attachedIntPin = 255;

  static void isr0(); static void isr1(); static void isr2(); static void isr3();
  static void isr4(); static void isr5(); static void isr6(); static void isr7();
  static void callIntSlot(uint8_t slot);

#if defined(ESP32)
  static void isrArg(void* arg);
#endif

  // ====== PCINT core (AVR) ======
#if defined(ARDUINO_ARCH_AVR)
  // для швидкого читання портів на AVR
  volatile uint8_t* _regA = nullptr;
  volatile uint8_t* _regB = nullptr;
  uint8_t _maskA = 0;
  uint8_t _maskB = 0;

  bool attachPCINT_common(); // реєстрація + включення масок (через Arduino макроси)

  // PCINT dispatcher по групах
  static const uint8_t MAX_PCINT_PER_GROUP = 12;
  static KRMEncoder* _pcintGroup[3][MAX_PCINT_PER_GROUP];
  static uint8_t _pcintCount[3];

  void registerToPcintGroup(uint8_t groupIndex);
  void handlePCINT_fast(); // без digitalRead

public:
  // ISRs по групах (потрібно public, бо викликається з глобального ISR)
  static void handlePCINTGroup(uint8_t groupIndex);
#endif



}; // class KRMEncoder

/////////////////////////////////////////////////////////////////////////////////////////////////////////
