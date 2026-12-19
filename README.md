# Smart Solar AI

My project to predict how much power a solar panel will make, using
temperature, humidity and sunlight. Building it step by step while
studying AI Engineering at UNIMORE, Modena.

## Phase 1 - Arduino Uno simulator (current)

I don't have a real panel and light sensor yet, so for now:

- a **potentiometer** acts as the sunlight (turn it = more/less sun)
- a **DHT22** gives real temperature and humidity
- the sketch estimates panel power and prints it over Serial as CSV

Hardware I have: Arduino Uno R3, DHT22 module (3 pin), potentiometer,
breadboard, jumper wires, USB cable.
Still to buy: ESP32, BH1750 light sensor, OLED display, relay.

### Wiring

Power rails first: Uno 5V to the red (+) rail, GND to the blue (-)
rail. Everything else takes power from the rails.

| Part | Connection |
|---|---|
| DHT22 + | (+) rail |
| DHT22 OUT | D2 |
| DHT22 - | (-) rail |
| Potentiometer left | (+) rail |
| Potentiometer middle | A0 |
| Potentiometer right | (-) rail |

On my breadboard the DHT22 sits in rows 10-12 and the potentiometer
in rows 20-22.

### Running it

1. Install **DHT sensor library** (Adafruit) + **Adafruit Unified
   Sensor** from the Arduino IDE Library Manager.
2. Open `SolarSim_Uno/SolarSim_Uno.ino`, upload to the Uno.
3. Serial Monitor at **115200** baud. Output looks like:

```
Temp_C,Humidity_%,Irradiance_Wm2,Est_Power_W
24.6,41.2,512,49.83
```

The estimate assumes a 100 W panel (`PANEL_RATED_W` in the sketch,
change it to your panel) and loses 0.4% per degree above 25 C.

## Uno R4 WiFi + LDR version

`SolarSim_UnoR4WiFi_LDR/` is the same idea on an Uno R4 WiFi, but
with a real light reading from an LDR instead of the potentiometer.
The LDR only gives a relative value, so it needs a quick calibration:
cover it fully, note the raw value, shine a torch on it, note that
value, and put both numbers in the sketch. A BH1750 will replace it
later for proper lux readings. WiFi/cloud comes after the sensors
work over Serial.

## Roadmap

- [x] Phase 1: Uno simulator (DHT22 + potentiometer)
- [ ] ESP32 migration
- [ ] BH1750 real light sensor
- [ ] OLED display
- [ ] Relay load switching
- [ ] Cloud upload + dashboard
- [ ] ML model for power prediction
