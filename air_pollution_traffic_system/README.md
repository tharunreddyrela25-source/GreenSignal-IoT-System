# 🚦 GreenSignal — Air Pollution Based Traffic Signal Management System

[![Platform](https://img.shields.io/badge/Platform-ESP8266%20NodeMCU-blue)]()
[![Language](https://img.shields.io/badge/Language-C%2B%2B%20%7C%20Python-green)]()
[![Sensor](https://img.shields.io/badge/Sensor-MQ135%20Gas%20Sensor-orange)]()
[![Domain](https://img.shields.io/badge/Domain-IoT%20%7C%20Embedded%20Systems-purple)]()

> An IoT-based intelligent traffic signal management system that dynamically adjusts signal timings based on real-time air pollution levels measured using MQ135 gas sensors — reducing vehicular emissions and improving urban air quality.

---

## 🌍 Problem Statement

Urban traffic intersections are a major source of air pollution. Vehicles idling at red lights emit high concentrations of CO2, NOx, and particulate matter. Current traffic systems ignore pollution data entirely — signals change based only on timers or vehicle count, not air quality.

**GreenSignal** solves this by integrating real-time pollution sensing into traffic signal control, prioritizing movement on cleaner road sides and locking all signals red during critical pollution events.

---

## 💡 Solution Overview

- **MQ135 gas sensor** measures air quality (PPM) at the intersection in real time
- **IR sensors** detect vehicle presence on each road approach
- **NodeMCU ESP8266** processes sensor data and controls 4-way traffic signals
- Signal timing adapts dynamically based on pollution thresholds:
  - 🟢 **Clean air (< 2000 PPM)** → Normal round-robin rotation
  - 🟡 **Moderate (2000–5000 PPM)** → Priority to least congested side
  - 🔴 **High pollution (> 5000 PPM)** → Restricted movement, pollution side held RED
  - 🚨 **Critical (> 8,000,000 PPM)** → ALL signals RED — no movement allowed

---

## 🏗️ System Architecture

```
┌─────────────────────────────────────────────────────┐
│                   SENSOR LAYER                      │
│  MQ135 (A0) ──→ Air Quality PPM                     │
│  IR Sensor 1 (D0) ──→ Side 1 vehicle detection      │
│  IR Sensor 2 (D1) ──→ Side 2 vehicle detection      │
│  IR Sensor 3 (D2) ──→ Side 3 vehicle detection      │
└──────────────────────┬──────────────────────────────┘
                       │
┌──────────────────────▼──────────────────────────────┐
│              PROCESSING LAYER (NodeMCU)             │
│  • Reads PPM every 1 second                         │
│  • Applies pollution threshold logic                │
│  • Selects green signal priority                    │
│  • Logs all readings via Serial Monitor             │
└──────────────────────┬──────────────────────────────┘
                       │
┌──────────────────────▼──────────────────────────────┐
│              ACTUATOR LAYER (Traffic LEDs)          │
│  Side 1: D3 (GREEN) / D4 (RED)                      │
│  Side 2: D5 (GREEN) / D6 (RED)                      │
│  Side 3: D7 (GREEN) / D8 (RED)                      │
│  Side 4: RX (GREEN) / TX (RED)                      │
└─────────────────────────────────────────────────────┘
```

---

## 📁 Project Structure

```
air_pollution_traffic_system/
├── src/
│   └── air_pollution_traffic.ino    # Main Arduino sketch (ESP8266)
├── simulation/
│   └── simulation.py               # Python simulation (no hardware needed)
├── docs/
│   └── circuit_and_components.md   # Wiring guide + component list
└── README.md
```

---

## 🔧 Hardware Requirements

| Component        | Qty | Purpose                        |
|------------------|-----|--------------------------------|
| NodeMCU ESP8266  | 1   | Microcontroller + WiFi         |
| MQ135 Gas Sensor | 1   | CO2/NOx air quality detection  |
| IR Sensor Module | 3   | Vehicle detection per side     |
| Green LEDs       | 4   | Traffic green signals          |
| Red LEDs         | 4   | Traffic red signals            |
| 220Ω Resistors   | 8   | LED current limiting           |
| Breadboard       | 1   | Prototyping                    |

---

## 🚀 Getting Started

### Hardware Setup
See [`docs/circuit_and_components.md`](docs/circuit_and_components.md) for full wiring guide.

### Arduino Upload
1. Install [Arduino IDE](https://www.arduino.cc/en/software)
2. Add ESP8266 board support URL:
   `http://arduino.esp8266.com/stable/package_esp8266com_index.json`
3. Install **MQ135 library** via Library Manager
4. Open `src/air_pollution_traffic.ino`
5. Select **NodeMCU 1.0 (ESP-12E Module)** + correct COM port
6. Upload and open Serial Monitor at **9600 baud**

### Run Python Simulation (No Hardware Needed)
```bash
python simulation/simulation.py
```
Simulates 8 pollution scenarios and shows signal state changes in terminal.

---

## 📊 Signal Control Logic

```
READ air_quality_ppm from MQ135
READ sensor_side1, sensor_side2, sensor_side3 from IR sensors

IF ppm > 8,000,000:
    → ALL SIGNALS RED (Critical pollution lockdown)

ELSE IF ppm < 2,000:
    → Normal round-robin: Side 1 → 2 → 3 → 4 (5s each)

ELSE:
    → Priority mode: Give GREEN to side with lowest vehicle density
    → Sides with no detected vehicles (sensor LOW) get priority
    → Default to Side 2 if all sides are occupied
```

---

## 🔮 Future Enhancements

- Blynk IoT dashboard integration for real-time mobile monitoring
- Multiple MQ135 sensors per side for per-lane pollution mapping  
- Machine learning model to predict pollution spikes and pre-adjust signals
- GPS-based rerouting recommendations to avoid high-pollution zones
- Integration with city-wide smart traffic management systems

---

## 👨‍💻 Authors

| Name           | Roll Number  |
|----------------|--------------|
| Tharun Reddy   | 218R1A05O5   |
| Boya Gururaj   | 218R1A05K7   |
| V Amrutha      | 218R1A05P7   |
| Vajrang Tengli | 218R1A05P9   |

**Guide:** Dr. Sheo Kumar, Professor, Dept. of CSE  
**Institution:** CMR Engineering College, Hyderabad (2024–2025)

---

## 📄 References

- IEEE: "An IoT-based Air Pollution Monitoring System For Smart Cities" — Harsh Gupta et al., 2019
- IEEE: "Design and Development of Air Pollution Monitoring System for Smart Cities" — G. Spandana et al., 2018
- IEEE: "A Traffic Congestion Monitoring System Using Wireless Sensors and IoT" — Nihal Kularatna et al.
