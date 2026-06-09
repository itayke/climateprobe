# Climate Probe

A tiny standalone bench logger: **classic ESP32 (WROOM-32) + BME280 + 1.44"
ST7735 128x128 TFT** on a breadboard. Polls the BME280 once a second and shows
temperature, humidity, and pressure on the screen. No input, no network.

Purpose: a control sensor placed *outside* an espresso device shell, so the
in-shell climate reading can be differenced against true ambient to measure
thermal drift.

## Wiring (classic ESP32 WROOM-32)

| Module | Signal | ESP32 |
| --- | --- | --- |
| TFT | SCK | 18 (VSPI) |
| TFT | MOSI / SDA | 23 (VSPI) |
| TFT | CS | 5 |
| TFT | DC / A0 | 15 |
| TFT | RST | 4 |
| TFT | LED, VCC | 3V3 |
| BME280 | SDA | 21 (I2C) |
| BME280 | SCL | 22 (I2C) |
| BME280 | VCC | 3V3 |
| both | GND | GND |

## Build

PlatformIO (`esp32dev`): `pio run -t upload && pio device monitor`.

## Gotchas

- **TFT tab variant** — if colors are inverted or there's a small border offset,
  swap `INITR_144GREENTAB` for `INITR_BLACKTAB` (or `REDTAB`).
- **BME280 address** — `0x76` or `0x77` depending on the SDO strap; the sketch
  tries both.
- **BMP280 imposters** — if humidity reads constant, the module is a BMP280
  (no humidity sensor).