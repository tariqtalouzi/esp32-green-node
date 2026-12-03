# 01 - Blink and Serial

First experiment in the ESP32 G.R.E.E.N. node build: blink an LED and print a counter to the Serial Monitor.

## What it does

- Turns an LED on for 1 second and off for 1 second, repeating.
- Prints `LED ON` and `LED OFF` to Serial at each change.
- Prints a counter that increases by 1 every full cycle.

## Hardware

- ESP32 (30-pin dev board)
- Onboard LED on GPIO 2 (tested first)
- External LED on GPIO 16 through a 220 ohm resistor, cathode to GND

## Setup

- Arduino IDE, board set to **ESP32 Dev Module**
- Serial Monitor at **115200 baud**

## Code

See `01-blink-serial.ino`. Pin and counter are declared as globals above `setup()`.

## What I learned

- Variables and constants declared outside `setup()` are visible to both `setup()` and `loop()`; ones declared inside a function are local to it.
- The Serial Monitor baud rate has to match `Serial.begin(115200)`, or the output is garbage.
- `delay()` takes milliseconds. It blocks everything else, so the next experiments will use `millis()` instead.
- GPIO 2 drives the onboard LED but is also boot-sensitive, so I moved the external LED to GPIO 16.

## Photo

![Circuit with external LED lit](blinking_led.jpg)
