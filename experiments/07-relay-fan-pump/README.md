# 07 - Relay, Fan and Pump

Seventh experiment in the ESP32 G.R.E.E.N. node build: switch real loads with a relay. A push button toggles a load through a 2-channel 5V relay module, first a 5V fan, then a small submersible water pump. The pump is the actuator the final node will use to water a plant.

## What it does

- Each button press toggles the load (fan or pump) on or off.
- Prints `Pump ON` / `Pump OFF` to the Serial Monitor. (The fan stage used the same code with the messages reading `Fan ON` / `Fan OFF`.)
- The relay is forced off at boot, so the load never starts by itself when the board powers up.

## Hardware

- ESP32 (30-pin dev board)
- 2-channel 5V relay module (channel 1 used), active-LOW
  - VCC to the board's 5V pin, GND to GND, IN1 to GPIO 26
- Push button: GPIO 17 to GND (internal pull-up)
- Load side, wired through the relay's **NO** (normally open) terminal:
  - Board 5V to relay COM
  - Relay NO to the load's red wire
  - Load's black wire to GND
- Loads tested one at a time:
  1. 5V DC fan
  2. 3-5V submersible pump with tube, sitting in a cup of water with the tube returning into the same cup, so water circulates and nothing spills
- For the pump: a 1N4007 diode across its two wires, stripe (cathode) toward the positive (red) wire, to absorb the voltage spike when the pump switches off

Low-voltage DC only. The relay never switches mains in this project. The cup is kept away from the breadboard, relay, and ESP32, and the pump stays fully submerged while it runs.

## Setup

- Arduino IDE, board set to **ESP32 Dev Module**
- Serial Monitor at **115200 baud**

## Code

See `07-relay-fan-pump.ino`. The sketch in the folder is the final pump version. The same code drove the fan earlier, with only the printed messages different; only the load-side wiring changes between the two.

- `RELAY_ON` and `RELAY_OFF` are named constants (`LOW` and `HIGH`), so the logic reads clearly and the polarity can be changed in one place.
- A button press (detected as a change to `LOW`) flips a `fanOn` variable, and the relay is written to match. The variable keeps the name from the fan stage; it tracks whether the current load (fan or pump) should be on.
- `RELAY_OFF` is written to the pin before `pinMode()` sets it as an output, so the relay does not click on for a moment at boot.
- Debounce: `delay(50)` after a change, then the pin is read again so the settled state is stored.

## How I tested it

1. **Click test:** blinked the relay pin every second with nothing on the terminals. The relay board's LED lit when the pin was `LOW`, which showed the module is **active-LOW**.
2. **Logic test:** ran the button toggle with the load disconnected and checked that each press clicked the relay and printed the matching message.
3. **Fan:** connected the fan through NO and toggled it with the button.
4. **Pump:** replaced the fan with the pump, added the flyback diode, and ran the same code with the pump submerged.

## What I learned

- **My relay module is active-LOW:** `LOW` turns it on and `HIGH` turns it off.
- The LED on the relay board only shows that a signal arrived. The click is what confirms the relay itself switched.
- Wiring the load through **NO** means it is off by default and runs only when the relay is energised, which is the safe default for a pump.
- The relay coil is powered from the board's 5V pin, and it still switched reliably from the ESP32's 3.3V signal.
- The same relay code switched a fan and a pump unchanged. Only the load side of the wiring differed.
- A pump is a small motor, so switching it off produces a voltage spike. The flyback diode across its terminals protects the relay contacts and the board, and the stripe must face the positive side.
- Pointing the tube back into the cup made a safe bench test: the pump moves water with no spills near the electronics.
- Testing in stages (clicks only, then fan, then pump) made it easy to tell whether a problem was in the code or the wiring.

## Limitations / next steps

This is a manual test, not a watering controller yet:

- There is no run timer. The load stays on until the button turns it off.
- There is no maximum run time and no dry-run protection. A pump running without water can be damaged, so I only ran it submerged and for short periods.
- The button debounce uses `delay(50)`, which blocks.

The final firmware will add a `millis()`-based timed run, a hard maximum run time that forces the relay off regardless of other logic, a water level check that blocks the pump when the tank is empty, and a cooldown between runs.

## Photo and video

Fan test:

![Relay and fan circuit](fan_circuit.jpg)

Pump test:

![Relay and pump circuit](pump_circuit.jpg)

[Demo video of the pump running](pump_video.mp4)
