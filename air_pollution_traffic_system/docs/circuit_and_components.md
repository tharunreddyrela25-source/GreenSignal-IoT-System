# GreenSignal — Circuit & Components Guide

## Components Required

| Component              | Quantity | Purpose                              |
|------------------------|----------|--------------------------------------|
| NodeMCU ESP8266        | 1        | Main microcontroller + WiFi          |
| MQ135 Gas Sensor       | 1        | Air quality / CO2 / NOx detection    |
| IR Sensor Module       | 3        | Vehicle detection on each road side  |
| LED (Green)            | 4        | Green traffic signal (one per side)  |
| LED (Red)              | 4        | Red traffic signal (one per side)    |
| Resistor 220Ω          | 8        | Current limiting for LEDs            |
| Breadboard             | 1        | Prototyping                          |
| Jumper Wires           | ~20      | Connections                          |
| USB Cable (Micro)      | 1        | Power + programming via Arduino IDE  |
| 5V Power Supply        | 1        | Power the NodeMCU                    |

---

## Pin Connections

### MQ135 Gas Sensor → NodeMCU
| MQ135 Pin | NodeMCU Pin | Description         |
|-----------|-------------|---------------------|
| VCC       | 3.3V        | Power               |
| GND       | GND         | Ground              |
| AOUT      | A0          | Analog PPM reading  |
| DOUT      | (not used)  | Digital threshold   |

### IR Sensors (Vehicle Detection) → NodeMCU
| IR Sensor | NodeMCU Pin | GPIO | Description      |
|-----------|-------------|------|------------------|
| IR1 OUT   | D0          | 16   | Side 1 detection |
| IR2 OUT   | D1          | 5    | Side 2 detection |
| IR3 OUT   | D2          | 4    | Side 3 detection |
| VCC (all) | 3.3V        | —    | Power            |
| GND (all) | GND         | —    | Ground           |

### Traffic Signal LEDs → NodeMCU
| Signal      | Color | NodeMCU Pin | GPIO |
|-------------|-------|-------------|------|
| Side 1 GREEN| Green | D3          | 0    |
| Side 1 RED  | Red   | D4          | 2    |
| Side 2 GREEN| Green | D5          | 14   |
| Side 2 RED  | Red   | D6          | 12   |
| Side 3 GREEN| Green | D7          | 13   |
| Side 3 RED  | Red   | D8          | 15   |
| Side 4 GREEN| Green | RX          | 3    |
| Side 4 RED  | Red   | TX          | 1    |

> Connect each LED in series with a 220Ω resistor between the GPIO pin and GND.

---

## System Architecture

```
[MQ135 Sensor] ──→ A0 ──→ [NodeMCU ESP8266]
[IR Sensor 1]  ──→ D0 ──→ [NodeMCU]  ──→ D3 (GREEN) / D4 (RED) → Signal 1
[IR Sensor 2]  ──→ D1 ──→ [NodeMCU]  ──→ D5 (GREEN) / D6 (RED) → Signal 2
[IR Sensor 3]  ──→ D2 ──→ [NodeMCU]  ──→ D7 (GREEN) / D8 (RED) → Signal 3
                                      ──→ RX (GREEN) / TX (RED)  → Signal 4
                           │
                      Serial Monitor (9600 baud)
                      Real-time PPM + signal state logs
```

---

## How It Works

1. **MQ135** reads CO2/NOx/pollution PPM every second via A0
2. **IR sensors** detect vehicle presence on each road side
3. **NodeMCU logic** evaluates pollution level:
   - **PPM < 2000** → Clean air: normal round-robin GREEN rotation
   - **PPM 2000–8000000** → Moderate/High: priority to side with least traffic
   - **PPM > 8000000** → Critical: ALL signals RED, no vehicle movement
4. **LEDs** reflect the signal state in real time
5. All readings printed to **Serial Monitor** at 9600 baud

---

## Setup Instructions

### Hardware
1. Wire components as per the pin table above
2. Connect NodeMCU to PC via USB

### Software
1. Install [Arduino IDE](https://www.arduino.cc/en/software)
2. Add ESP8266 board: File → Preferences → Board Manager URL:
   `http://arduino.esp8266.com/stable/package_esp8266com_index.json`
3. Install **MQ135 library**: Sketch → Include Library → Manage Libraries → search "MQ135"
4. Open `src/air_pollution_traffic.ino` in Arduino IDE
5. Select Board: **NodeMCU 1.0 (ESP-12E Module)**
6. Select correct COM port
7. Upload → Open Serial Monitor at **9600 baud**

### Simulation (No Hardware)
```bash
python simulation/simulation.py
```
Runs 8 test cycles showing signal logic with different PPM values.
