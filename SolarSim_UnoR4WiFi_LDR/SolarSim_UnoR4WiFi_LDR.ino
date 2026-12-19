// Smart Solar AI - Uno R4 WiFi + LDR version
// Same as Phase 1 but light comes from a real LDR instead of the pot.
// WiFi part will come later, first checking sensors over Serial.
//
// Board: Arduino UNO R4 WiFi (USB-C cable, not the Uno R3 one)
// Wiring:
//   5V -> (+) rail, GND -> (-) rail
//   DHT22: + to (+) rail, OUT to D2, - to (-) rail
//   LDR divider: (+) rail -> LDR -> node -> 10k resistor -> (-) rail
//                node goes to A1
//   More light = LDR resistance drops = A1 reading goes up.
//
// LDR calibration (do this once):
//   cover the LDR fully, note LDR_Raw in Serial Monitor -> darkRaw
//   shine phone torch on it, note LDR_Raw -> brightRaw
//   update the two values below and upload again.
//   This is only an estimate, real lux needs the BH1750 later.
//
// Libraries: DHT sensor library + Adafruit Unified Sensor

#include <DHT.h>

#define DHT_PIN 2
#define LDR_PIN A1

DHT dht(DHT_PIN, DHT22);

float panelWatts = 100.0;
float maxSun = 1000.0;

// TODO: replace with my measured values after first test
float darkRaw = 50.0;
float brightRaw = 950.0;

float readLdr() {
  long total = 0;
  for (int i = 0; i < 10; i++) {
    total += analogRead(LDR_PIN);
    delay(2);
  }
  return total / 10.0;
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  Serial.println("Smart Solar AI (R4 WiFi + LDR) starting...");
  Serial.println("Temp_C,Humidity_%,LDR_Raw,Irradiance_Est_Wm2,Est_Power_W");
}

void loop() {
  float humidity = dht.readHumidity();
  float temp = dht.readTemperature();
  float ldr = readLdr();

  if (isnan(humidity) || isnan(temp)) {
    Serial.print("DHT22 not responding, check wiring");
    Serial.print(" | LDR_Raw=");
    Serial.println(ldr, 0);
    delay(2000);
    return;
  }

  // where are we between dark and bright? 0.0 to 1.0
  float lightLevel = (ldr - darkRaw) / (brightRaw - darkRaw);
  if (lightLevel < 0) lightLevel = 0;
  if (lightLevel > 1) lightLevel = 1;
  float irradiance = lightLevel * maxSun;

  float tempFactor = 1.0 - 0.004 * (temp - 25.0);
  if (tempFactor < 0) tempFactor = 0;

  float power = panelWatts * (irradiance / 1000.0) * tempFactor;

  Serial.print(temp, 1);
  Serial.print(",");
  Serial.print(humidity, 1);
  Serial.print(",");
  Serial.print(ldr, 0);
  Serial.print(",");
  Serial.print(irradiance, 0);
  Serial.print(",");
  Serial.println(power, 2);

  delay(2000);
}
