# 04 - Analog Reads, Averaging and readPercent()

Fourth experiment in the ESP32 G.R.E.E.N. node build: read analog sensors, smooth the noise, and turn a reading into a 0-100 percentage. The final node's soil and water level sensors are analog, so this is the pattern they will reuse.

## What it does

Twice a second (non-blocking `millis()` timer) the sketch prints, for both a potentiometer and a light sensor:

- the raw ADC reading (0-4095)
- the average of 10 readings
- the value converted to a 0-100 percentage

## Hardware

- ESP32 (30-pin dev board)
- 10K potentiometer: outer legs to 3.3V and GND, middle leg to GPIO 32
- Photoresistor (LDR) voltage divider: 3.3V - LDR - junction - 10 kohm resistor - GND, junction to GPIO 33

## Setup

- Arduino IDE, board set to **ESP32 Dev Module**
- Serial Monitor at **115200 baud**
- Analog sensors are on GPIO 32 and 33 (ADC1), which keep working when Wi-Fi is on

## Code

See `04-analog-reads.ino`.

- `average(pin, samples)` reads a pin several times and returns the mean, summed in a `long` to avoid overflow.
- `readPercent(pin, samples)` calls `average()`, uses `map()` to convert 0-4095 to 0-100, and wraps the result in `constrain()` so out-of-range readings can never give a percentage below 0 or above 100. This matters for the soil sensor, whose readings may fall outside the calibrated range.

## What I learned

- The ESP32 ADC is 12-bit: 0 to 4095 for 0 V to 3.3 V.
- Readings are never perfectly steady. With the pot held still, the raw value wobbled by a few counts (about 816-822 in my log). Averaging several samples smooths this.
- **Debugging:** the LDR read a constant 4095. A reading stuck at the maximum means the pin is pulled to full voltage. The LDR and resistor legs were not seated properly in the breadboard, so the divider had no path to ground. Reseating them and wiring the junction to GPIO 33 fixed it.
- The LDR swung across the full range (0 to 4095) with a finger and a phone light. Real soil sensors usually have a narrower range, so calibration in a later experiment will need measured dry and wet values.
- A function can call other functions, and a function with parameters can be reused for any analog pin.
- `map()` works in whole numbers, so the percentage moves in steps of 1.

## Photo and output

![Circuit with potentiometer and LDR](analog_circuit.jpg)

![Serial Monitor output](serial_output.jpg)
