# KRM Library for Arduino

## UA

**KRM** — це допоміжна бібліотека для Arduino, створена для спрощення програмування роботів, електронних пристроїв та навчальних проєктів.

Бібліотека об’єднує власні функції та логіку керування, які часто використовуються в робототехніці, зокрема для роботи з джойстиками, двигунами, драйверами моторів та керування рухом.

## 🔧 Основний функціонал
 • Розширені аналоги map(): Fmap (float), Smap (safe/clamped для long), SFmap (float + clamp)
  • Танкова логіка керування (tank drive mix): deadzone, нормалізація у -1000..1000,
    визначення потужності/напрямку/стопу для лівого та правого двигунів
  • Планувальник задач на millis(): KRMTask + KRMTaskManager (без delay)
  • Інкрементальний енкодер A/B: KRMEncoder з підтримкою:
    - attachInterrupt (INT)
    - PCINT для AVR (ATmega328P / ATmega2560)
    - ESP32 interrupts

## 👨‍💻 Автор

**Коваль Роман**

## 💡 Ідея бібліотеки

Ідея бібліотеки — зібрати власні зручні функції та логіку в одному місці, щоб:
- спростити написання коду
- зробити програми читабельнішими
- пришвидшити розробку навчальних та практичних Arduino-проєктів


## EN

**KRM** is a helper library for Arduino designed to simplify the programming of robots, electronic devices, and educational projects.

The library combines custom utility functions and control logic commonly used in robotics, including work with joysticks, motors, motor drivers, and motion control.

## 🔧 Core Features

* Extended alternatives to `map()`:

  * **Fmap** (float mapping)
  * **Smap** (safe / clamped mapping for `long`)
  * **SFmap** (float mapping with output clamping)
* Tank drive control logic:

  * deadzone handling
  * normalization to the **-1000..1000** range
  * power, direction, and stop state calculation for left and right motors
* `millis()`-based task scheduler:

  * **KRMTask** and **KRMTaskManager**
  * non-blocking execution (no `delay()`)
* Incremental A/B encoder support:

  * `attachInterrupt` (INT)
  * PCINT for AVR (ATmega328P / ATmega2560)
  * ESP32 interrupts

## 👨‍💻 Author

**Roman Koval**

## 💡 Library Concept

The idea of the library is to collect convenient custom functions and control logic in one place in order to:

* simplify code writing
* improve code readability
* speed up the development of educational and practical Arduino projects
