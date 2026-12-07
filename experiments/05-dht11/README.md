# 05 - DHT11 Temperature and Humidity

Fifth experiment in the ESP32 G.R.E.E.N. node build: read a DHT11 sensor without blocking, and handle failed reads safely.

## What it does

- Reads temperature (°C) and humidity (%) every 2 seconds using a `millis()` timer.
- Prints both values on one line to the Serial Monitor.
- If a read fails, prints an error message instead of using bad data.

## Hardware

- ESP32 (30-pin dev board)
- DHT11 sensor: power from 3.3V, ground to GND, data to GPIO 4

## Setup

- Arduino IDE, board set to **ESP32 Dev Module**
- Serial Monitor at **115200 baud**
- Library: **DHT sensor library by Adafruit** (plus Adafruit Unified Sensor), installed from the Library Manager

## Code

See `05-dht11.ino`.

- A `millis()` timer triggers a read every 2 seconds (the DHT11 cannot be read much faster than about once per second).
- `readTemperature()` and `readHumidity()` return `NaN` when a read fails. An `isnan()` check on both values decides whether to print the reading or an error.

## What I learned

- A failed read returns `NaN`, not an error code. Any comparison with `NaN` is false, so code like `if (humidity < 30)` would silently do nothing. Checking with `isnan()` before using a value matters for the final node, where a dead sensor must not quietly stop the pump or alerts.
- Variables declared inside an `if` block only exist inside it. My first version declared the readings inside the timer but printed outside it, which would not compile.
- `Serial.printf()` needs `%f` (here `%.1f`) for floats, not `%d`. A literal percent sign must be written `%%`, and lines need `\n` or they run together.
- The timer should update its timestamp even when a read fails, so it does not retry on every pass.
- The DHT11 is slow and low-resolution: humidity moves in whole percent steps.

## Tests

- **Breath test:** breathing on the sensor made humidity rise quickly, with temperature lagging slightly behind. Both took noticeably longer to fall back down than to rise, so the sensor responds fast to sudden moisture but recovers slowly. Worth remembering for the final node: readings reflect conditions a few seconds ago, not instantly.
- **Unplug test:** unplugging the data wire made the sketch print `DHT11 read failed` instead of a reading, and normal readings resumed when I plugged it back in. This confirmed the `isnan()` check works.

## Photo and output

![Circuit with DHT11](dht11_circuit.jpg)

![Serial Monitor output](serial_output_dht11.jpg)
