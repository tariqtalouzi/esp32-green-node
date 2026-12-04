# 02 - LED and Button

Second experiment in the ESP32 G.R.E.E.N. node build: read a push button with the internal pull-up and light an LED while it is held.

## What it does

- LED on GPIO 16 turns on while the button is held and off when it is released.
- Prints `Button Pressed` / `Button Released` to Serial once per change, not on every loop pass.

## Hardware

- ESP32 (30-pin dev board)
- LED on GPIO 16 through a 220 ohm resistor, cathode to GND
- Tactile button on GPIO 17, other side to GND (no external resistor; uses `INPUT_PULLUP`)

## Setup

- Arduino IDE, board set to **ESP32 Dev Module**
- Serial Monitor at **115200 baud**

## Code

See `02-led-button.ino`. `lastState` is a global so it remembers the previous button reading between loop passes, and the Serial print only runs when the reading changes.

## What I learned

- With `INPUT_PULLUP` the pin reads HIGH when idle and LOW when pressed, so the logic is inverted.
- Printing inside the plain `if`/`else` flooded the Serial Monitor, because `loop()` runs thousands of times per second. Comparing the current reading to the previous one fixed it.
- A tactile button's legs on the same side are already connected. My first wiring had both wires on one side, so the pin was always LOW and the LED was always on. Rotating the button 90 degrees fixed it.
- One press sometimes printed twice because of button bounce. A short settle delay after a detected change (`delay(50)`) cleaned it up.
- `else` takes no condition (`else if` does), and `==` compares while `=` assigns.

## Known limitation / next step

`delay(50)` freezes the whole program for 50 ms. Experiment 03 replaces it with a non-blocking `millis()` timer.

## Photo

![Circuit with LED and button](button_led.jpg)
