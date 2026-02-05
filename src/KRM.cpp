#include "KRM.h"

#if defined(ARDUINO_ARCH_AVR)
#include <avr/interrupt.h>
#endif


// Допоміжний clamp для float
static float clampf(float v, float a, float b) {
  float mn = min(a, b);
  float mx = max(a, b);
  if (v < mn) return mn;
  if (v > mx) return mx;
  return v;
}

// Допоміжний clamp для long
static long clampl(long v, long a, long b) {
  long mn = min(a, b);
  long mx = max(a, b);
  if (v < mn) return mn;
  if (v > mx) return mx;
  return v;
}

// Fmap — float map: як map(), але для дробових чисел
float Fmap(float x, float in_min, float in_max, float out_min, float out_max) {
  if (in_max == in_min) {
    return out_min;
  }
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

// Smap — safe map: як Arduino map(), але з clamp по виходу
long Smap(long x, long in_min, long in_max, long out_min, long out_max) {
  if (in_max == in_min) {
    return out_min;
  }

  long y = (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
  return clampl(y, out_min, out_max);
}

// SFmap — clamped float map: Fmap + clamp по виходу
float SFmap(float x, float in_min, float in_max, float out_min, float out_max) {
  float y = Fmap(x, in_min, in_max, out_min, out_max);
  return clampf(y, out_min, out_max);
}

////////////////////////////////////////////////////////////////////////////////////////////

// ===================== Танкова схема =====================

// ===== Глобальні змінні =====
volatile int TD_rawX = 0;           // // сирий газ (raw throttle)
volatile int TD_rawY = 0;           // // сирий руль (raw steering)

volatile int TD_xPermille = 0;      // // газ -1000..1000 (throttle permille)
volatile int TD_yPermille = 0;      // // руль -1000..1000 (steering permille)

volatile int TD_leftPermille = 0;   // // ліве колесо -1000..1000 (left mix)
volatile int TD_rightPermille = 0;  // // праве колесо -1000..1000 (right mix)

// ===== helpers (локальні) =====
static int clampi(int v, int lo, int hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

static int mapi(long x, long in_min, long in_max, long out_min, long out_max) {
  if (in_max == in_min) return (int)out_min; // // захист від ділення на 0 (div0 guard)
  return (int)((x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min);
}

// Перетворює input у значення -1000..1000 з deadzone.
// minVal..deadMin => -1000..-1
// deadMin..deadMax => 0
// deadMax..maxVal => 1..1000
static int inputToPermille(int input, int minVal, int deadMin, int deadMax, int maxVal) {
  int v = clampi(input, minVal, maxVal); // // обрізаю діапазон (clamp range)

  if (v >= deadMin && v <= deadMax) return 0; // // люфт (deadzone)

  if (v < deadMin) {
    int p = mapi(v, minVal, deadMin, -1000, 0);
    if (p == 0) p = -1; // // щоб не “залипало” (avoid sticking)
    return clampi(p, -1000, -1);
  }

  int p = mapi(v, deadMax, maxVal, 0, 1000);
  if (p == 0) p = 1; // // щоб не “залипало” (avoid sticking)
  return clampi(p, 1, 1000);
}

static void recomputeMix() {
  // 1) Танковий розворот: газ = 0 (тобто input в deadzone), руль крутить колеса у різні боки
  if (TD_xPermille == 0) {
    TD_leftPermille  = clampi(TD_yPermille, -1000, 1000);
    TD_rightPermille = clampi(-TD_yPermille, -1000, 1000);
    return;
  }

  // 2) Звичайний мікс: throttle ± steering
  int l = TD_xPermille + TD_yPermille;
  int r = TD_xPermille - TD_yPermille;

  TD_leftPermille  = clampi(l, -1000, 1000);
  TD_rightPermille = clampi(r, -1000, 1000);
}

// 1‰ => minValue, 1000‰ => maxValue, 0 => 0
// Завжди повертає 0..maxValue (без знаку), напрямок береш з LeftReverse/RightReverse.
static int permilleToValueAbs(int permille, int minValue, int maxValue) {
  if (permille == 0) return 0; // // стоп (stop)

  int absP = abs(permille);    // // модуль (absolute)
  absP = clampi(absP, 1, 1000);

  int value = mapi(absP, 1, 1000, minValue, maxValue);
  return clampi(value, 0, maxValue); // // не менше 0 (never negative)
}

// ===== public API =====
void Accelerator(int input, int minBack, int deadBack, int deadFwd, int maxFwd) {
  TD_rawX = input; // // зберігаю сирий газ (store raw throttle)
  TD_xPermille = inputToPermille(input, minBack, deadBack, deadFwd, maxFwd);
  recomputeMix(); // // обчислення тут (compute here)
}

void Control(int input, int minLeft, int deadLeft, int deadRight, int maxRight) {
  TD_rawY = input; // // зберігаю сирий руль (store raw steering)
  TD_yPermille = inputToPermille(input, minLeft, deadLeft, deadRight, maxRight);
  recomputeMix(); // // обчислення тут (compute here)
}

// ===== 6 getter-функцій =====
int LeftPower(int minValue, int maxValue) {
  return permilleToValueAbs(TD_leftPermille, minValue, maxValue);
}

int RightPower(int minValue, int maxValue) {
  return permilleToValueAbs(TD_rightPermille, minValue, maxValue);
}

uint8_t LeftStop() {
  return (TD_leftPermille == 0) ? 1 : 0;
}

uint8_t RightStop() {
  return (TD_rightPermille == 0) ? 1 : 0;
}

uint8_t LeftReverse() {
  return (TD_leftPermille < 0) ? 1 : 0;
}

uint8_t RightReverse() {
  return (TD_rightPermille < 0) ? 1 : 0;
}


////////////////////////////////////////////////////////////////////////////////////////////

// ===================== KRMTask =====================

KRMTask::KRMTask(TaskCallback cb, uint32_t intervalMs)
  : _callback(cb), _interval(intervalMs) {
  _lastRun = millis();
  KRMTaskManager::add(this);   // 🔥 авто-реєстрація
}

void KRMTask::tickInternal(uint32_t now) {
  if (_paused || !_callback) return;

  if (now - _lastRun >= _interval) {
    _lastRun = now;
    _callback();
  }
}

void KRMTask::setInterval(uint32_t ms) {
  _interval = ms;
}

uint32_t KRMTask::getInterval() const {
  return _interval;
}

void KRMTask::pause() {
  _paused = true;
}

void KRMTask::resume() {
  if (_paused) {
    _paused = false;
    _lastRun = millis();
  }
}

bool KRMTask::isPaused() const {
  return _paused;
}

void KRMTask::restart() {
  _lastRun = millis();
}

void KRMTask::runNow() {
  if (_callback && !_paused) {
    _lastRun = millis();
    _callback();
  }
}

void KRMTask::runIfReady() {
  uint32_t now = millis();
  if (!_paused && _callback && (now - _lastRun >= _interval)) {
    _lastRun = now;
    _callback();
  }
}

// ===================== KRMTaskManager =====================

KRMTask* KRMTaskManager::_tasks[MAX_TASKS] = { nullptr };
uint8_t KRMTaskManager::_count = 0;

bool KRMTaskManager::add(KRMTask* task) {
  if (_count >= MAX_TASKS) return false;
  _tasks[_count++] = task;
  return true;
}

void KRMTaskManager::tick() {
  uint32_t now = millis();
  for (uint8_t i = 0; i < _count; i++) {
    if (_tasks[i]) {
      _tasks[i]->tickInternal(now);
    }
  }
}



////////////////////////////////////////////////////////////////////////////////////////////

// Таблиця переходів як у твоєму коді
static const int8_t transitionTable[4][4] = {
  {  0,  1, -1,  0 },
  { -1,  0,  0,  1 },
  {  1,  0,  0, -1 },
  {  0, -1,  1,  0 }
};

// ====== INT dispatcher storage ======
KRMEncoder* KRMEncoder::_intSlots[KRMEncoder::MAX_INT_SLOTS] = { nullptr };
uint8_t KRMEncoder::_intSlotCount = 0;

KRMEncoder::KRMEncoder(uint8_t pinA, uint8_t pinB) : _pinA(pinA), _pinB(pinB) {}

void KRMEncoder::begin(bool pullups) {
  if (pullups) {
    pinMode(_pinA, INPUT_PULLUP);
    pinMode(_pinB, INPUT_PULLUP);
  } else {
    pinMode(_pinA, INPUT);
    pinMode(_pinB, INPUT);
  }

#if defined(ARDUINO_ARCH_AVR)
  _regA  = portInputRegister(digitalPinToPort(_pinA));
  _regB  = portInputRegister(digitalPinToPort(_pinB));
  _maskA = digitalPinToBitMask(_pinA);
  _maskB = digitalPinToBitMask(_pinB);
#endif

  _prevState = readAB();
}

inline uint8_t KRMEncoder::readAB() const {
#if defined(ARDUINO_ARCH_AVR)
  uint8_t a = ((*_regA & _maskA) ? 1 : 0);
  uint8_t b = ((*_regB & _maskB) ? 1 : 0);
  return (a << 1) | b;
#else
  // ESP32/інші: digitalRead достатньо для MVP
  uint8_t a = (digitalRead(_pinA) ? 1 : 0);
  uint8_t b = (digitalRead(_pinB) ? 1 : 0);
  return (a << 1) | b;
#endif
}

void KRMEncoder::handleISR() {
  uint8_t curr = readAB();
  if (curr != _prevState) {
    _pos += transitionTable[_prevState & 3][curr & 3];
    _prevState = curr;
  }
}

// ====== API ======
long KRMEncoder::getPosition() {
  noInterrupts();
  long v = _pos;
  interrupts();
  return v;
}

void KRMEncoder::setPosition(long v) {
  noInterrupts();
  _pos = v;
  interrupts();
}

void KRMEncoder::reset() { setPosition(0); }

// ====== INT (attachInterrupt) ======
void KRMEncoder::callIntSlot(uint8_t slot) {
  if (slot < MAX_INT_SLOTS && _intSlots[slot]) _intSlots[slot]->handleISR();
}

void KRMEncoder::isr0(){ callIntSlot(0); }
void KRMEncoder::isr1(){ callIntSlot(1); }
void KRMEncoder::isr2(){ callIntSlot(2); }
void KRMEncoder::isr3(){ callIntSlot(3); }
void KRMEncoder::isr4(){ callIntSlot(4); }
void KRMEncoder::isr5(){ callIntSlot(5); }
void KRMEncoder::isr6(){ callIntSlot(6); }
void KRMEncoder::isr7(){ callIntSlot(7); }

#if defined(ESP32)
void KRMEncoder::isrArg(void* arg) {
  KRMEncoder* self = (KRMEncoder*)arg;
  if (self) self->handleISR();
}
#endif

bool KRMEncoder::attachINT(uint8_t interruptPin, int mode) {
  _attachedIntPin = interruptPin;

#if defined(ESP32)
  // на ESP32 краще користуватись attachESP32()
  (void)mode;
  return false;
#else
  int inum = digitalPinToInterrupt(_attachedIntPin);
  if (inum < 0) return false;

  if (_intSlot < 0) {
    if (_intSlotCount >= MAX_INT_SLOTS) return false;
    _intSlot = _intSlotCount;
    _intSlots[_intSlot] = this;
    _intSlotCount++;
  }

  _attachedIntNum = inum;

  switch (_intSlot) {
    case 0: attachInterrupt(_attachedIntNum, isr0, mode); break;
    case 1: attachInterrupt(_attachedIntNum, isr1, mode); break;
    case 2: attachInterrupt(_attachedIntNum, isr2, mode); break;
    case 3: attachInterrupt(_attachedIntNum, isr3, mode); break;
    case 4: attachInterrupt(_attachedIntNum, isr4, mode); break;
    case 5: attachInterrupt(_attachedIntNum, isr5, mode); break;
    case 6: attachInterrupt(_attachedIntNum, isr6, mode); break;
    case 7: attachInterrupt(_attachedIntNum, isr7, mode); break;
    default: return false;
  }
  return true;
#endif
}

void KRMEncoder::detachINT() {
#if !defined(ESP32)
  if (_attachedIntNum >= 0) detachInterrupt(_attachedIntNum);
  _attachedIntNum = -1;
  _attachedIntPin = 255;
#endif
}

// ====== ESP32 ======
bool KRMEncoder::attachESP32(uint8_t interruptPin, int mode) {
#if defined(ESP32)
  _attachedIntPin = interruptPin;
  attachInterruptArg(_attachedIntPin, &KRMEncoder::isrArg, this, mode);
  return true;
#else
  (void)interruptPin; (void)mode;
  return false;
#endif
}


#if !defined(ARDUINO_ARCH_AVR)
bool KRMEncoder::attachPCINT328() { return false; }
bool KRMEncoder::attachPCINT2560() { return false; }
#endif




#if defined(ARDUINO_ARCH_AVR)
// ====== PCINT storage ======
KRMEncoder* KRMEncoder::_pcintGroup[3][KRMEncoder::MAX_PCINT_PER_GROUP] = { { nullptr } };
uint8_t KRMEncoder::_pcintCount[3] = { 0, 0, 0 };

void KRMEncoder::registerToPcintGroup(uint8_t groupIndex) {
  if (groupIndex > 2) return;
  uint8_t& n = _pcintCount[groupIndex];
  if (n >= MAX_PCINT_PER_GROUP) return;
  _pcintGroup[groupIndex][n++] = this;
}

void KRMEncoder::handlePCINT_fast() {
  // швидко, як у твоєму коді, але універсально через регістри/маски
  uint8_t curr = readAB();
  if (curr != _prevState) {
    _pos += transitionTable[_prevState & 3][curr & 3];
    _prevState = curr;
  }
}

void KRMEncoder::handlePCINTGroup(uint8_t groupIndex) {
  if (groupIndex > 2) return;
  for (uint8_t i = 0; i < _pcintCount[groupIndex]; i++) {
    if (_pcintGroup[groupIndex][i]) _pcintGroup[groupIndex][i]->handlePCINT_fast();
  }
}

// Реальні ISR для AVR
ISR(PCINT0_vect) { KRMEncoder::handlePCINTGroup(0); }
ISR(PCINT1_vect) { KRMEncoder::handlePCINTGroup(1); }
ISR(PCINT2_vect) { KRMEncoder::handlePCINTGroup(2); }

// спільна логіка (через Arduino core макроси, щоб було правильно і на 328, і на 2560)
bool KRMEncoder::attachPCINT_common() {
  // Визначаємо, чи підтримується PCINT для обох пінів
  if (!digitalPinToPCICR(_pinA) || !digitalPinToPCICR(_pinB)) return false;

  // Увімкнути групу PCINT для pinA
  *digitalPinToPCICR(_pinA) |= (1 << digitalPinToPCICRbit(_pinA));
  *digitalPinToPCMSK(_pinA) |= (1 << digitalPinToPCMSKbit(_pinA));

  // Увімкнути групу PCINT для pinB
  *digitalPinToPCICR(_pinB) |= (1 << digitalPinToPCICRbit(_pinB));
  *digitalPinToPCMSK(_pinB) |= (1 << digitalPinToPCMSKbit(_pinB));

  // Реєстрація в групи (0/1/2)
  uint8_t ga = digitalPinToPCICRbit(_pinA);
  uint8_t gb = digitalPinToPCICRbit(_pinB);

  // ga/gb — це 0..2 (PCIE0..PCIE2) у AVR
  registerToPcintGroup(ga);
  if (gb != ga) registerToPcintGroup(gb);

  return true;
}

// ====== PCINT 328 ======
bool KRMEncoder::attachPCINT328() {
#if defined(__AVR_ATmega328P__)
  return attachPCINT_common();
#else
  return false;
#endif
}

// ====== PCINT 2560 ======
bool KRMEncoder::attachPCINT2560() {
#if defined(__AVR_ATmega2560__)
  return attachPCINT_common();
#else
  return false;
#endif
}

#endif // ARDUINO_ARCH_AVR