// Climate Probe — classic ESP32 + BME280 + 1.44" ST7735 (128x128).
//
// A standalone bench reference: polls the BME280 once a second and shows
// temperature, humidity, and pressure on the TFT. No input, no network. Built
// to sit OUTSIDE an espresso device shell as a control sensor, so the in-shell
// reading can be differenced against true ambient to measure thermal drift.
//
// Wiring (classic ESP32 WROOM-32):
//   TFT  SCK -> 18   MOSI(SDA) -> 23   CS -> 5   DC(A0) -> 2   RST -> 4
//        LED -> 3V3        VCC -> 3V3        GND -> GND
//   BME  SDA -> 21   SCL -> 22   VCC -> 3V3   GND -> GND
// SCK/MOSI/CS are the ESP32 VSPI defaults and SDA/SCL the I2C defaults, so the
// Adafruit libraries pick them up without any pin config.

#include <Adafruit_BME280.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>
#include <Wire.h>

// --- Pins ---
constexpr int8_t  kTftCs   = 5;
constexpr int8_t  kTftDc   = 2;
constexpr int8_t  kTftRst  = 4;
constexpr int     kI2cSda  = 21;
constexpr int     kI2cScl  = 22;
constexpr uint8_t kBmeAddr = 0x76;  // some modules strap to 0x77

Adafruit_ST7735 tft(kTftCs, kTftDc, kTftRst);  // hardware VSPI (SCK 18 / MOSI 23)
Adafruit_BME280 bme;
bool s_bme_ok = false;

// One labelled reading: the label is painted once in setup(); the value below
// it is cleared and redrawn each tick so only the value area flickers.
struct Row {
  int16_t  y;
  const char* label;
  uint16_t color;
};
constexpr Row kRows[] = {
    {20, "TEMP  C", ST77XX_ORANGE},
    {58, "HUM   %", ST77XX_CYAN},
    {96, "PRES hPa", ST77XX_WHITE},
};

void drawValue(const Row& r, const String& s) {
  tft.fillRect(0, r.y + 12, 128, 18, ST77XX_BLACK);  // wipe previous value
  tft.setCursor(6, r.y + 12);
  tft.setTextColor(r.color);
  tft.setTextSize(2);
  tft.print(s);
}

void setup() {
  Serial.begin(115200);

  tft.initR(INITR_144GREENTAB);  // 128x128 variant; try BLACKTAB if colors/offset are off
  tft.setRotation(0);
  tft.fillScreen(ST77XX_BLACK);

  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(6, 4);
  tft.print("CLIMATE PROBE");
  for (const Row& r : kRows) {
    tft.setCursor(6, r.y);
    tft.setTextColor(r.color);
    tft.setTextSize(1);
    tft.print(r.label);
  }

  Wire.begin(kI2cSda, kI2cScl);
  s_bme_ok = bme.begin(kBmeAddr) || bme.begin(0x77);
  if (s_bme_ok) {
    // Forced mode + light oversampling: keeps self-heating low and predictable
    // so it cancels when this probe is differenced against another BME280.
    bme.setSampling(Adafruit_BME280::MODE_FORCED,
                    Adafruit_BME280::SAMPLING_X1,   // temperature
                    Adafruit_BME280::SAMPLING_X1,   // pressure
                    Adafruit_BME280::SAMPLING_X1,   // humidity
                    Adafruit_BME280::FILTER_OFF);
  } else {
    Serial.println("BME280 not found at 0x76 or 0x77");
    drawValue(kRows[0], "NO BME");
  }
}

void loop() {
  if (s_bme_ok) {
    bme.takeForcedMeasurement();
    const float t = bme.readTemperature();
    const float h = bme.readHumidity();
    const float p = bme.readPressure() / 100.0f;  // Pa -> hPa
    drawValue(kRows[0], String(t, 1));
    drawValue(kRows[1], String(h, 0));
    drawValue(kRows[2], String(p, 1));
    Serial.printf("T=%.2fC H=%.1f%% P=%.1fhPa\n", t, h, p);
  }
  delay(1000);
}