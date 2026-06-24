# 🌱 Automated Irrigation Controller (Actuator Logic)
### Project 2 — Closed-Loop Feedback System

![Arduino](https://img.shields.io/badge/Arduino-Uno-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)
![Wokwi](https://img.shields.io/badge/Simulated-Wokwi-7B2FBE?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Complete-brightgreen?style=for-the-badge)

---

## 📌 Project Overview

An **automated, closed-loop feedback system** that reads real-time soil moisture data and activates a **5V relay module** (simulating a water pump actuator) when the soil is too dry. Demonstrates core embedded systems concepts: **ADC**, **threshold logic gates**, and **digital actuator control**.

---

## 🎯 Goals & Key Requirements

| Requirement | Implementation |
|---|---|
| Read analog input from Soil Moisture Sensor | `analogRead(A0)` — 0 to 1023 ADC range |
| Design an explicit threshold logic gate | `if (rawValue > DRY_THRESHOLD)` |
| Trigger a 5V relay to switch pump ON/OFF | `digitalWrite(RELAY_PIN, LOW/HIGH)` |
| Closed-loop feedback system | Continuously monitors and reacts every 2 seconds |

---

## 🔧 Hardware Components

| Component | Qty | Pin |
|---|---|---|
| Arduino Uno | 1 | — |
| Soil Moisture Sensor (Analog) | 1 | A0 |
| 5V Relay Module (Active-LOW) | 1 | D7 |
| Green LED (Pump ON indicator) | 1 | D8 |
| Red LED (Pump OFF indicator) | 1 | D9 |
| 220Ω Resistor | 2 | (series with LEDs) |
| Jumper Wires | — | — |

---

## 🔌 Circuit Diagram

```
Soil Moisture Sensor          Arduino Uno
┌─────────────────┐          ┌──────────────────┐
│  VCC  ──────────┼──────────┤ 5V               │
│  GND  ──────────┼──────────┤ GND              │
│  AOUT ──────────┼──────────┤ A0  (ADC Input)  │
└─────────────────┘          │                  │
                             │ D7  ─────────────┼──── Relay IN
5V Relay Module              │ D8  ─[220Ω]──────┼──── Green LED (+)
┌─────────────────┐          │ D9  ─[220Ω]──────┼──── Red LED (+)
│  VCC  ──────────┼──────────┤ 5V               │
│  GND  ──────────┼──────────┤ GND              │
│  IN   ──────────┼──────────┤ D7               │
│  [COM→Water Pump connected here]               │
└─────────────────┘          └──────────────────┘
```

---

## 🧠 How It Works — Logic Flow

```
┌─────────────────────────────────────────────────────┐
│                  MAIN LOOP (every 2s)               │
│                                                     │
│  1. ADC READ  →  analogRead(A0)  →  raw: 0–1023    │
│       ↓                                             │
│  2. THRESHOLD GATE                                  │
│       raw > 500 ?                                   │
│       ├── YES (Too Dry) → pumpOn()  → Relay LOW     │
│       └── NO  (Adequate)→ pumpOff() → Relay HIGH    │
│       ↓                                             │
│  3. INDICATORS                                      │
│       Pump ON  → Green LED ON  / Red LED OFF        │
│       Pump OFF → Red LED ON    / Green LED OFF      │
│       ↓                                             │
│  4. SERIAL MONITOR → Print ADC, %, status           │
└─────────────────────────────────────────────────────┘
```

---

## 🖥️ Serial Monitor Output (Sample)

```
=== Automated Irrigation Controller ===
Initializing...
Dry threshold set to: 500
System Ready. Monitoring soil moisture...

--------------------------------------------
ADC Raw Value  : 720
Moisture Level : 30 %
Soil Status    : TOO DRY  ⚠
Pump State     : ON  💧
--------------------------------------------

>>> RELAY TRIGGERED: Water Pump ACTIVATED <<<

--------------------------------------------
ADC Raw Value  : 280
Moisture Level : 73 %
Soil Status    : ADEQUATE ✓
Pump State     : OFF
--------------------------------------------

>>> RELAY RELEASED:  Water Pump DEACTIVATED <<<
```

---

## 🧪 Simulate on Wokwi (No Hardware Needed!)

> **🔗 [https://wokwi.com/projects/467734482377384961]

### Steps to simulate:
1. Go to [wokwi.com](https://wokwi.com) → **New Project** → **Arduino Uno**
2. Replace `sketch.ino` with code from [`src/irrigation_controller.ino`](src/irrigation_controller.ino)
3. Click **"+"** → Add parts: **Soil Moisture Sensor**, **Relay Module**, **2x LED**, **2x Resistor**
4. Wire components as per the circuit diagram above
5. Press **▶ Play** and drag the moisture slider to simulate dry/wet soil
6. Watch the relay and LEDs respond in real-time!

---

## 📂 Repository Structure

```
automated-irrigation-controller/
│
├── src/
│   └── irrigation_controller.ino   # Main Arduino sketch
│
├── circuit/
│   ├── diagram.json                # Wokwi circuit file
│   └── sketch.yaml                 # Wokwi project config
│
├── docs/
│   └── wokwi_screenshot.png        # Circuit simulation screenshot
│
└── README.md                       # This file
```

---

## 🎓 Key Skills Demonstrated

| Skill | Description |
|---|---|
| **Analog-to-Digital Conversion (ADC)** | Reading 10-bit (0–1023) values from analog sensor |
| **Threshold Logic Gate** | Explicit `if/else` comparison to make binary decision |
| **Electronic Relay Mechanics** | Active-LOW relay switching to control high-power output |
| **Closed-Loop Feedback** | Continuous sense → decide → actuate cycle |
| **Digital Output Control** | `digitalWrite()` for relay and LED indicators |

---

## ⚙️ Customization

To adjust the sensitivity, change the threshold in the code:
```cpp
// In irrigation_controller.ino, line ~24
const int DRY_THRESHOLD = 500;  // ← Change this value
// Lower value = triggers pump sooner (more sensitive)
// Higher value = only triggers when very dry
```