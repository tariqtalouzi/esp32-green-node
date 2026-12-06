# 03 - Non-blocking Timers with millis()

Third experiment in the ESP32 G.R.E.E.N. node build: run two independent timers without `delay()`, so the program never freezes.

## What it does

- Toggles an LED every 500 ms (blink timer).
- Prints a message to Serial every 2 seconds (print timer).
- Neither timer affects the other; changing one interval does not shift the other.

## Hardware

- ESP32 (30-pin dev board)
- LED on GPIO 16 through a 220 ohm resistor, cathode to GND

## Setup

- Arduino IDE, board set to **ESP32 Dev Module**
- Serial Monitor at **115200 baud**

## How it works

Each timer stores the time it last fired in an `unsigned long`. Every pass through `loop()`, it checks `millis() - lastTime >= interval`. If true, it does its job and resets its own timestamp. Nothing ever waits.

See `03-millis-timers.ino`.

## What I learned

- `millis()` returns milliseconds since boot, so it needs `unsigned long`, not `int`.
- The subtraction form (`now - last >= interval`) stays correct when the counter overflows after about 50 days; `now > last + interval` does not.
- My first version had an `else` branch that set the LED `LOW` on every pass, so it was only on for microseconds and looked dim. Once the timer sets `led_state` and writes it, nothing should touch the LED until the next event.
- A timer must reset its own timestamp inside its `if`. My print timer did not at first, so it flooded the Serial Monitor after the first 2 seconds.
- Timestamp and state variables are declared globally, because a variable declared inside `loop()` resets on every pass.

## Why this matters for the final build

The final node reads sensors, runs the pump for a fixed time, and rate-limits phone alerts at the same time. All of that depends on this pattern.

## Photo

![Circuit with blinking LED and Serial Monitor](millis_experiment.jpg)
