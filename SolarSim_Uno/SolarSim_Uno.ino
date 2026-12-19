// Smart Solar AI - Phase 1
// Uno simulator: potentiometer = sunlight, DHT22 = temp + humidity.
// Prints estimated panel power over Serial as CSV.
//
// Wiring:
//   5V -> (+) rail, GND -> (-) rail
//   DHT22: + to (+) rail, OUT to D2, - to (-) rail
//   Potentiometer: sides to (+) and (-) rails, middle pin to A0
//
// Libraries: DHT sensor library + Adafruit Unified Sensor

#include <DHT.h>

#define DHT_PIN 2
#define POT_PIN A0

DHT dht(DHT_PIN, DHT22);

float panelWatts = 100.0;   // my assumed panel size, change later
float maxSun = 1000.0;      // W/m2 when pot is turned fully

// average a few readings, pot value jumps around otherwise
float readPot() {
  long total = 0;
  for (int i = 0; i < 10; i++) {
    total += analogRead(POT_PIN);
    delay(2);
  }
  return total / 10.0;
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  Serial.println("Smart Solar AI starting...");
  Serial.println("Temp_C,Humidity_%,Irradiance_Wm2,Est_Power_W");
}

void loop() {
  float humidity = dht.readHumidity();
  float temp = dht.readTemperature();

  if (isnan(humidity) || isnan(temp)) {
    Serial.println("DHT22 not responding, check wiring");
    delay(2000);
    return;
  }

  float pot = readPot();                       // 0 to 1023
  float irradiance = pot / 1023.0 * maxSun;    // W/m2

  // panels lose about 0.4% power for every degree above 25
  float tempFactor = 1.0 - 0.004 * (temp - 25.0);
  if (tempFactor < 0) tempFactor = 0;

  float power = panelWatts * (irradiance / 1000.0) * tempFactor;

  Serial.print(temp, 1);
  Serial.print(",");
  Serial.print(humidity, 1);
  Serial.print(",");
  Serial.print(irradiance, 0);
  Serial.print(",");
  Serial.println(power, 2);

  delay(2000);  // DHT22 is slow, needs 2 sec between reads
}
