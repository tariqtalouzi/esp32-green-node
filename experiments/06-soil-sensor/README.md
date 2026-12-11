# 06 - Soil Moisture Sensor with Switched Power

Sixth experiment in the ESP32 G.R.E.E.N. node build: read a resistive soil moisture sensor that is powered only while measuring, calibrate it, and convert the reading to a 0-100% moisture value.

## What it does

- Powers the sensor from a GPIO pin, waits for the reading to settle, takes an average of 10 readings, then powers the sensor off.
- Converts the raw reading to a percentage (0% = dry, 100% = wet).
- Prints the raw average and the percentage every 5 seconds for testing.

## Why switched power

The sensor is a resistive type with two bare metal prongs. Current flowing through wet metal corrodes them. Powering the sensor only while measuring cuts the time current flows by a large factor, which should extend the probe's life. In the final node the measurement interval will be minutes, not seconds.

## Hardware

- ESP32 (30-pin dev board)
- Resistive soil moisture sensor module
  - VCC to GPIO 25 (so the pin can switch power on and off)
  - GND to GND
  - AO (analog out) to GPIO 34 (ADC1, input only)
  - DO not connected

## Setup

- Arduino IDE, board set to **ESP32 Dev Module**
- Serial Monitor at **115200 baud**

## Code

See `06-soil-sensor.ino`.

- `average(pin, samples)` returns the mean of several ADC readings.
- `readSoilRaw()` powers the sensor, waits 200 ms, averages 10 readings, powers it off, and returns the raw value.
- `readSoilPercent(raw)` converts a raw value to 0-100 with `map()` and `constrain()`. It takes the reading as a parameter so the sensor is powered only once per cycle and the printed raw value and percentage come from the same measurement.

## Calibration (bench test, water and tissue, not real soil)

| Condition | Raw average |
|-----------|-------------|
| Dry (in air) | 4095 |
| Prong tips in water | ~2650 |
| Wet tissue | ~2000 |
| Prongs fully in water | ~1610 |

Constants used: `dry_value = 4095`, `wet_value = 1610`. Lower raw values mean wetter.

## Results with the final sketch

| Condition | Raw average | Percentage |
|-----------|-------------|------------|
| Air | 4095 | 0% |
| Damp cloth | 2020 | 83% |
| Damp cloth | 1997 | 84% |
| Prongs fully in water | 1713 | 95% |

The fully-wet reading (1713) was about 100 counts higher than my calibration value (1610), so the sensor read 95% instead of 100%. Insertion depth and contact vary between tests.

## What I learned

- Readings depend on how deep the prongs are in the water: the more prong in contact, the lower the reading. In a real pot the probe must always be inserted to the same depth, or the percentage will drift for reasons unrelated to moisture.
- This module reads **lower when wetter**, so `map()` takes the dry value first (`map(raw, dry_value, wet_value, 0, 100)`).
- A dry reading of exactly 4095 is the ADC's maximum, so it means "saturated", not a precise measurement.
- A function declared to return a value must `return` one, and variables exist only inside the function that declares them. My first version used a variable from another function and forgot the returns.
- My first version powered the sensor twice per cycle because `readSoilPercent()` called `readSoilRaw()` itself. Passing the raw value in as a parameter fixed it.
- `map()` uses whole numbers, so percentages move in steps of 1 and truncate rather than round.

## Limitations

- Calibrated in water and tissue, not soil. Water is likely wetter than any soil I will measure, so wet soil will probably read nearer to the middle of the range. I will recalibrate in real soil during the final integration.
- Resistive probes still corrode slowly, even with switched power. A capacitive sensor would be the upgrade path.


## Photo and output

![Soil sensor circuit](soil_sensor_circuit.jpg)

![Serial Monitor output](serial_output.jpg)
