# 💊 MedBot – Smart Medication Reminder System

An IoT-based smart medication reminder system developed using ESP32 and Blynk IoT to help users keep track of their medication schedules through automated visual and audible notifications.

## 📌 Project Overview

MedBot is a smart medication reminder designed to make medication management easier and more convenient.

The system uses an ESP32 microcontroller integrated with Blynk IoT to manage medication reminders. A reed switch monitors the medication container, while a buzzer and RGB LED provide audible and visual notifications.

## ✨ Features

- Smart medication reminders using Blynk IoT.
- Wi-Fi connectivity through ESP32.
- Audible alerts using a passive buzzer.
- Visual notifications using a common-anode RGB LED.
- Medication container monitoring using a reed switch.
- Missed reminder detection with a 15-second threshold.

## 🔧 Hardware Components

| Component | Purpose |
|---|---|
| ESP32 DevKit | Main microcontroller |
| Reed Switch | Detects medication container state |
| Passive Buzzer | Provides audible alerts |
| Common-Anode RGB LED | Provides visual indications |

## 💻 Software and Technologies

- Embedded C/C++
- ESP32
- Blynk IoT Platform
- Visual Studio Code
- PlatformIO

## 🔌 GPIO Pin Configuration

| Component | ESP32 GPIO |
|---|---|
| Reed Switch | GPIO 33 |
| Red LED | GPIO 14 |
| Green LED | GPIO 12 |
| Blue LED | GPIO 13 |
| Passive Buzzer | GPIO 2 |

## ⚙️ Working Principle

1. The ESP32 connects to the Blynk IoT platform.
2. Medication reminders are managed through the IoT platform.
3. When a reminder is triggered, the buzzer and RGB LED provide notifications.
4. The reed switch detects changes in the medication container's state.
5. If a reminder is not acknowledged within 15 seconds, it is treated as a missed reminder.

## 📂 Project Structure

```text
MedBot/
│
├── include/
├── lib/
├── src/
│   ├── main.cpp
│   ├── BlynkEdgent.h
│   ├── BlynkState.h
│   ├── ConfigMode.h
│   ├── ConfigStore.h
│   ├── Console.h
│   ├── Indicator.h
│   ├── OTA.h
│   ├── ResetButton.h
│   └── Settings.h
│
├── test/
├── platformio.ini
├── .gitignore
└── README.md
```

## 🚀 Future Improvements

- Medication history tracking.
- Multiple medication schedules.
- Missed reminder history.
- Improved medication intake verification.
- Enhanced notification and monitoring features.

## ⚠️ Limitations

The reed switch detects the state of the medication container. Opening the container alone cannot confirm that the user has actually consumed the medication.

## 👨‍💻 Development

Developed as a Microcontrollers and IoT project.

**Project Name:** MedBot – Smart Medication Reminder System

**Controller:** ESP32 DevKit

**IoT Platform:** Blynk
