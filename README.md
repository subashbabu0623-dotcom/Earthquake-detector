# 🌍 Earthquake Detector Using Arduino Nano

An Arduino-based **Earthquake Detection and Vibration Alert System** that detects vibrations using an SW-420 vibration sensor. The system indicates vibration intensity through three LEDs (Green, Yellow, and Red) and an active buzzer to provide instant alerts.

## 📌 Project Overview

This project is designed to detect ground vibrations and classify them into three levels:

- 🟢 **GREEN – Stable:** No significant vibration detected.
- 🟡 **YELLOW – Mild Vibration:** Small vibrations detected.
- 🔴 **RED – High Vibration:** Strong vibrations detected with a continuous buzzer alarm.

The system uses an Arduino Nano to process sensor signals and activate the corresponding LED and buzzer.

## 🛠️ Components Required

| S.No | Component | Quantity |
|---|---|---|
| 1 | Arduino Nano | 1 |
| 2 | SW-420 Vibration Sensor | 1 |
| 3 | Green LED | 1 |
| 4 | Yellow LED | 1 |
| 5 | Red LED | 1 |
| 6 | Active Buzzer | 1 |
| 7 | 220Ω Resistors | 3 |
| 8 | Jumper Wires | As required |
| 9 | Breadboard | 1 |
| 10 | USB Cable | 1 |

## 🔌 Circuit Connections

### SW-420 Vibration Sensor

| Sensor Pin | Arduino Nano |
|---|---|
| VCC | 5V |
| GND | GND |
| DO | D2 |

### LED Connections

| LED | Arduino Pin | Connection |
|---|---|---|
| Green LED | D5 | 220Ω Resistor |
| Yellow LED | D6 | 220Ω Resistor |
| Red LED | D7 | 220Ω Resistor |

Connect each LED's short leg (negative) to GND.

### Buzzer Connection

| Buzzer Pin | Arduino Nano |
|---|---|
| Positive (+) | D8 |
| Negative (-) | GND |

## ⚙️ Working Principle

1. The SW-420 vibration sensor detects vibrations in its surroundings.
2. The sensor sends digital signals to Arduino Nano.
3. Arduino counts vibration pulses within a 500-millisecond time window.
4. Based on the number of pulses, the system determines the vibration level.
5. The corresponding LED turns ON.
6. When strong vibration is detected, the buzzer produces a continuous alarm.
7. When vibrations stop, the alert remains visible for a short period before returning to the stable condition.

## 🚦 Vibration Detection Levels

| Detection Level | Pulse Count | LED Indication | Buzzer |
|---|---:|---|---|
| Stable | 0–1 | 🟢 Green | OFF |
| Mild | 2–7 | 🟡 Yellow | Short Beep |
| High | 8 or more | 🔴 Red | Continuous Beeping |

*Pulse thresholds are configurable in the Arduino code.*

## 💻 Software Requirements

- Arduino IDE
- Arduino Nano board support
- USB Cable
- Arduino C/C++ programming

No external libraries are required.

## 🚀 Installation and Setup

1. Download or clone this repository.
2. Open the Arduino IDE.
3. Connect the Arduino Nano to your computer.
4. Open the `.ino` source code file.
5. Select **Tools → Board → Arduino Nano**.
6. Select the correct COM port.
7. Upload the code to the Arduino Nano.
8. Open Serial Monitor and set the baud rate to **9600**.
9. Keep the device still during the initial 2-second calibration.

## 🔧 Adjustable Parameters

You can modify the following values in the source code to adjust the detector's sensitivity.

| Parameter | Default Value | Purpose |
|---|---:|---|
| WINDOW_MS | 500 ms | Vibration counting duration |
| MILD_PULSES | 2 | Mild vibration threshold |
| HARD_PULSES | 8 | High vibration threshold |
| DEBOUNCE_MS | 5 ms | Prevents duplicate pulse counting |
| HOLD_MS | 2500 ms | Alert holding duration |
| BEEP_MS | 150 ms | Buzzer blinking speed |

## 📟 Serial Monitor Output

Example output:

```text
Calibrating... keep device still
Idle state = HIGH
Detector ready.
Pulses: 3  ->  YELLOW (mild vibration)
Pulses: 10  ->  RED (HARD VIBRATION!)
Pulses: 0  ->  GREEN (stable)
```

## 🌟 Key Features

- Real-time vibration detection.
- Three-level vibration indication.
- Automatic sensor idle-state calibration.
- Audible alert using an active buzzer.
- Adjustable sensitivity settings.
- Non-blocking buzzer operation.
- Simple and low-cost hardware design.

## 🎯 Applications

- Educational electronics projects.
- Basic vibration monitoring.
- Science exhibitions and engineering demonstrations.
- Experimental earthquake-alert prototypes.
- Vibration detection in buildings and structures.

## 🔮 Future Improvements

- Add an LCD display to show vibration levels.
- Integrate GSM for SMS notifications.
- Add Wi-Fi connectivity using ESP8266 or ESP32.
- Store vibration readings for analysis.
- Develop a mobile application for remote monitoring.

## ⚠️ Important Note

This is an educational vibration-detection prototype, not a certified earthquake early-warning or seismic measurement system. The SW-420 detects mechanical vibration and cannot reliably identify earthquakes or distinguish them from other sources of movement. It should not be used as a replacement for professional earthquake warning systems.

## 👨‍💻 Project Information

**Project Name:** Earthquake Detector Using Arduino Nano  
**Controller:** Arduino Nano  
**Sensor:** SW-420 Vibration Sensor  
**Programming Language:** Arduino C/C++  
**Project Type:** Embedded Systems / IoT Prototype

---

⭐ If you find this project useful, consider giving this repository a star on GitHub!
