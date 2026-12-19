/*
  Smart Solar AI - Alternative: Arduino Uno R4 WiFi + LDR (18 Dec 2026)

  Board: Arduino UNO R4 WiFi (select this exact board in Arduino IDE).
  Cable: USB-C (the Uno R3 USB-B cable will not fit).
  WiFi is built in (ESP32-S3 module, WiFiS3 library) - cloud code comes
  in the next step; this sketch first proves the sensors over Serial.

  Wiring (keeps the existing Phase 1 breadboard layout):
    Arduino 5V  -> (+) red rail
    Arduino GND -> (-) blue rail
    DHT22 module: 10e (+) -> (+) rail, 12e (-) -> (-) rail, 11e (OUT) -> D2
    LDR + resistor voltage divider (new, rows 25-29):
      LDR legs:        25a and 27a   (LDR has no polarity)
      Resistor legs:   27b and 29b   (10k ohm recommended; photo value
                                      unconfirmed, check bands/multimeter)
      (+) rail -> 25e                (5V into LDR)
      27e -> Arduino A1              (divider node = light reading)
      (-) rail -> 29e                (resistor to GND)
    Brighter light -> LDR resistance drops -> A1 voltage rises.

  Libraries (Arduino IDE Library Manager):
    - DHT sensor library (by Adafruit) + Adafruit Unified Sensor

  Calibration: LDR gives a relative reading, not lux / W/m2.
  Cover the LDR fully and note LDR_Raw (dark), then shine a phone
  torch / bright light on it and note LDR_Raw (bright). Put those two
  numbers in LDR_DARK_RAW and LDR_BRIGHT_RAW below and re-upload;
  Irradiance_Est_Wm2 is then scaled between them (estimate only,
  BH1750 would be needed for real lux).
*/

#include <DHT.h>

#define DHT_PIN 2
#define DHT_TYPE DHT22
#define LDR_PIN A1

const float PANEL_RATED_W = 100.0;  // watts at 1000 W/m2, 25 C (assumed)
const float TEMP_COEFF = -0.004;    // -0.4% per degree C above 25 C
const float MAX_IRRADIANCE = 1000.0;

// TODO after first Serial test: replace with your measured raw values.
const float LDR_DARK_RAW = 50.0;    // LDR fully covered
const float LDR_BRIGHT_RAW = 950.0; // LDR in bright light / torch

DHT dht(DHT_PIN, DHT_TYPE);

float readLdrAveraged() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(LDR_PIN);  // default 10-bit: 0..1023
    delay(2);
  }
  return sum / 10.0;
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  Serial.println("Smart Solar AI - Uno R4 WiFi + LDR starting");
  Serial.println("Temp_C,Humidity_%,LDR_Raw,Irradiance_Est_Wm2,Est_Power_W");
}

void loop() {
  float humidity = dht.readHumidity();
  float tempC = dht.readTemperature();
  float ldrRaw = readLdrAveraged();

  float lightFraction = (ldrRaw - LDR_DARK_RAW) /
                        (LDR_BRIGHT_RAW - LDR_DARK_RAW);
  if (lightFraction < 0) lightFraction = 0;
  if (lightFraction > 1) lightFraction = 1;
  float irradiance = lightFraction * MAX_IRRADIANCE;

  if (isnan(humidity) || isnan(tempC)) {
    Serial.print("DHT22 read failed - check OUT->D2, +->5V rail, -->GND rail");
    Serial.print(" | LDR_Raw=");
    Serial.println(ldrRaw, 0);
    delay(2000);
    return;
  }

  float tempFactor = 1.0 + TEMP_COEFF * (tempC - 25.0);
  if (tempFactor < 0) tempFactor = 0;
  float estPower = PANEL_RATED_W * (irradiance / 1000.0) * tempFactor;

  Serial.print(tempC, 1);
  Serial.print(",");
  Serial.print(humidity, 1);
  Serial.print(",");
  Serial.print(ldrRaw, 0);
  Serial.print(",");
  Serial.print(irradiance, 0);
  Serial.print(",");
  Serial.println(estPower, 2);

  delay(2000);  // DHT22 needs ~2 s between reads
}
