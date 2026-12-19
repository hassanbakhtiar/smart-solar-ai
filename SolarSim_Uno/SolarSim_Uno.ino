/*
  Smart Solar AI - Phase 1: Arduino Uno simulator
  Hardware (8 jumper wires, breadboard power rails):
    Arduino 5V -> (+) rail, Arduino GND -> (-) rail
    DHT22 module:  10e (+) -> (+) rail, 12e (-) -> (-) rail, 11e (OUT) -> D2
    Potentiometer: 20e -> (+) rail, 22e -> (-) rail, 21e middle (wiper) -> A0
                   The potentiometer simulates solar irradiance.
  Libraries (install via Arduino IDE Library Manager):
    - DHT sensor library (by Adafruit)
    - Adafruit Unified Sensor (dependency)
*/

#include <DHT.h>

#define DHT_PIN   2
#define DHT_TYPE  DHT22
#define POT_PIN   A0

// Change this to your (simulated) panel rating later.
const float PANEL_RATED_W   = 100.0;  // watts at 1000 W/m2, 25 C
const float TEMP_COEFF      = -0.004; // -0.4% per degree C above 25 C
const float MAX_IRRADIANCE  = 1000.0; // W/m2 at full potentiometer turn

DHT dht(DHT_PIN, DHT_TYPE);

float readPotAveraged() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(POT_PIN);
    delay(2);
  }
  return sum / 10.0;
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  Serial.println("Smart Solar AI - Uno simulator starting");
  Serial.println("Temp_C,Humidity_%,Irradiance_Wm2,Est_Power_W");
}

void loop() {
  float humidity = dht.readHumidity();
  float tempC    = dht.readTemperature();
  float potRaw   = readPotAveraged();              // 0..1023 (pot on 5V rail)
  float irradiance = (potRaw / 1023.0) * MAX_IRRADIANCE;

  if (isnan(humidity) || isnan(tempC)) {
    Serial.println("DHT22 read failed - check OUT->D2, +->5V rail, -->GND rail");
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
  Serial.print(irradiance, 0);
  Serial.print(",");
  Serial.println(estPower, 2);

  delay(2000);  // DHT22 needs ~2 s between reads
}
