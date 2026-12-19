# Smart Solar AI — IoT Based Solar Energy Prediction and Optimization System

## Phase 1: Arduino Uno simulator (current)
Hardware owned: Arduino Uno R3, 3-pin DHT22 module (+, OUT, -), potentiometer,
breadboard, jumper wires, USB cable.
Not yet owned: ESP32, BH1750, OLED, relay.

### Wiring (USB unplugged while wiring) — rail version, 17 Dec 2026
Hassan clarified he has more wires ("total 6 wires" meant 6 connected),
so the standard 8-wire rail plan applies (a brief 6-wire direct variant
with potentiometer on 3.3V was prepared and then superseded):
- DHT22 pins in 10a (+), 11a (OUT), 12a (-); potentiometer in 20a, 21a, 22a
- Arduino 5V -> (+) red rail; Arduino GND -> (-) blue rail
  (rails are the side lines by the red/blue stripes, not holes like 1a)
- (+) rail -> 10e; (-) rail -> 12e; 11e -> Arduino DIGITAL pin 2
- (+) rail -> 20e; 21e (middle) -> A0; (-) rail -> 22e
- Potentiometer simulates solar irradiance, full 0-1023 ADC range.
- Hassan had 12e connected to Arduino 2 and 5V in 1a on 17 Dec (following
  an earlier Claude chat); corrected to 11e -> D2 and 5V -> (+) rail.
  On 17 Dec evening he confirmed each wire in turn (5V top +, GND top -,
  10e->+8, 12e->-10, 11e->Arduino 2, 20e->+15, 21e->A0, then "AGAY" after
  the 22e->-15 instruction), so wiring is treated as complete, not
  photo-verified. USB power-on, library install, upload and Serial
  output are next.

### Code
`SolarSim_Uno/SolarSim_Uno.ino` — reads DHT22 (D2) + potentiometer (A0),
estimates panel power, prints CSV lines at 115200 baud.
Assumption to confirm: simulated panel rating 100 W (change PANEL_RATED_W).
Libraries needed: DHT sensor library + Adafruit Unified Sensor.

### Later phases (planned)
ESP32 migration, BH1750 light sensor, OLED, relay, cloud, dashboard, GitHub Pages.

### Open items
- Confirm 11e -> D2 wire seated; potentiometer wiring; first Serial Monitor output.
- Full original project spec (162-line paste) not received in full — only summary.
