# Smart Sensor & Actuator Control System

## Overview
This repository contains C++ firmware for an embedded hardware system designed to process multi-modal sensor data and control physical actuators. The system reads analog and digital signals from a flex sensor and an IR sensor, processes the raw data, and provides real-time visual feedback via an OLED display. Additionally, it handles motor control utilizing an L298N driver.

## Hardware Architecture
* **Microcontroller:** *(e.g., ESP32, STM32)*
* **Display:** OLED Display
* **Sensors:** 
  * Flex Sensor (Biomechanical input)
  * IR Sensor (Proximity/Object detection)
* **Motor Driver:** L298N Dual H-Bridge Driver
* **Actuators:** DC/Servo Motors

## Software Dependencies
The project relies on the following libraries. Ensure they are installed in your development environment before compiling:
* **[U8g2lib](https://github.com/olikraus/u8g2):** A monochrome graphics library used for rendering raw statistical data and system statuses on the OLED display.

## System Features
* **Real-Time Data Visualization:** Displays raw sensor readings directly on the OLED without unnecessary visual bloat.
* **Responsive Actuation:** Triggers the L298N motor driver based on specific thresholds hit by the flex and IR sensors.
* **Hardware-Level Integration:** Direct GPIO and I2C/SPI manipulation for low-latency hardware communication.

## Pin Configuration (Wiring Guide)
*(Note: Update these pin assignments based on your specific microcontroller and PCB layout)*

| Component | Microcontroller Pin | Description |
| :--- | :--- | :--- |
| **OLED SDA** | `GPIO XX` | I2C Data |
| **OLED SCL** | `GPIO XX` | I2C Clock |
| **Flex Sensor** | `GPIO XX` | Analog Input |
| **IR Sensor** | `GPIO XX` | Digital Input |
| **L298N IN1** | `GPIO XX` | Motor Direction 1 |
| **L298N IN2** | `GPIO XX` | Motor Direction 2 |
| **L298N ENA** | `GPIO XX` | PWM Speed Control |

## Installation & Flashing
1. Clone this repository to your local machine.
2. Open the project in your preferred IDE (e.g., PlatformIO, Arduino IDE).
3. Install the required `U8g2` dependency.
4. Select your target microcontroller board and compile.
5. Flash the firmware via USB.

## Future Scope
* Implementation of dedicated hardware system design documentation.
* Advanced raw statistical data logging for further analysis.
