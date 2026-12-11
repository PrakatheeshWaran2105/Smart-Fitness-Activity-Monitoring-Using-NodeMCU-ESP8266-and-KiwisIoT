# Smart Fitness Activity Monitoring Using NodeMCU ESP8266 and KiwisIoT

## Introduction

The Smart Fitness Activity Monitoring System is an IoT-based project designed to monitor physical movement and environmental conditions using sensors and a NodeMCU ESP8266.

The project uses an MPU6050 accelerometer and gyroscope sensor to detect movement intensity and classify activity into different levels. A DHT11 sensor measures surrounding temperature and humidity, while an active buzzer provides an alert when high movement intensity is detected.

The collected sensor data is transmitted to the KiwisIoT cloud platform through Wi-Fi for real-time monitoring.

## Project Overview

This project demonstrates a simple IoT-based fitness activity monitoring system.

The MPU6050 continuously measures acceleration along three axes. The NodeMCU processes these readings and estimates movement intensity. Based on the calculated intensity, the system identifies four activity levels:

- IDLE
- LIGHT
- MODERATE
- HIGH

The DHT11 sensor collects environmental temperature and humidity readings. When movement intensity exceeds the configured threshold, the active buzzer is activated.

All sensor readings and activity information are sent to the KiwisIoT dashboard.

## Features

- Real-time physical movement detection.
- Movement intensity estimation using MPU6050.
- Four activity classifications: IDLE, LIGHT, MODERATE and HIGH.
- Ambient temperature monitoring.
- Ambient humidity monitoring.
- Buzzer alert during high movement intensity.
- Wi-Fi connectivity using NodeMCU ESP8266.
- Real-time cloud monitoring through KiwisIoT.
- Serial Monitor output for sensor debugging.

## Hardware Components

| No. | Component | Quantity |
|---|---|---:|
| 1 | NodeMCU ESP8266 | 1 |
| 2 | MPU6050 Accelerometer and Gyroscope Sensor | 1 |
| 3 | DHT11 Temperature and Humidity Sensor | 1 |
| 4 | Active Buzzer | 1 |
| 5 | Breadboard | 1 |
| 6 | Jumper Wires | As required |
| 7 | USB Cable | 1 |

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- DHT Sensor Library
- Adafruit Unified Sensor Library
- Compatible KiwisIoT Library
- KiwisIoT Cloud Platform

## Circuit Connections

### MPU6050 to NodeMCU ESP8266

| MPU6050 Pin | NodeMCU Pin |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | D2 |
| SCL | D1 |

### DHT11 to NodeMCU ESP8266

| DHT11 Pin | NodeMCU Pin |
|---|---|
| VCC | 3V3 |
| DATA | D4 |
| GND | GND |

### Active Buzzer to NodeMCU ESP8266

| Buzzer Pin | NodeMCU Pin |
|---|---|
| Positive (+) | D7* |
| Negative (-) | GND |

*Use a suitable transistor driver if the buzzer requires more current than the GPIO can safely provide. A bare DHT11 sensor may require a pull-up resistor on its DATA line.*

## Working Principle

1. The MPU6050 measures acceleration along the X, Y and Z axes.
2. The NodeMCU reads the sensor data through the I2C communication interface.
3. The acceleration magnitude is calculated.
4. The approximate gravity component is removed to estimate movement intensity.
5. The system classifies the activity as IDLE, LIGHT, MODERATE or HIGH.
6. The DHT11 measures ambient temperature and humidity.
7. When movement intensity crosses the configured HIGH threshold, the active buzzer is activated.
8. The NodeMCU sends the sensor readings and activity status to the KiwisIoT cloud platform.

## KiwisIoT Dashboard Monitoring

The project sends five data values to the KiwisIoT dashboard.

| Channel | Parameter | Description |
|---|---|---|
| 0 | Temperature | Ambient temperature in °C |
| 1 | Humidity | Ambient humidity in % |
| 2 | Movement Intensity | Calculated movement value |
| 3 | Activity Status | 0 = IDLE, 1 = LIGHT, 2 = MODERATE, 3 = HIGH |
| 4 | Alert Status | 0 = Normal, 1 = Alert |

## Arduino Code

The complete Arduino source code is available in this repository.

**File name:** `Smart_Fitness_Activity_Monitoring.ino`

Before uploading the code:

1. Enter your Wi-Fi network name.
2. Enter your Wi-Fi password.
3. Enter your KiwisIoT dashboard ID.
4. Install the required libraries.
5. Select NodeMCU 1.0 (ESP-12E Module) in Arduino IDE.
6. Upload the program.

## Applications

- Personal physical activity monitoring prototypes.
- Fitness activity tracking demonstrations.
- Movement detection systems.
- Exercise monitoring experiments.
- Wearable IoT sensor prototypes.
- Embedded systems and IoT learning projects.

## Advantages

- Simple and affordable hardware setup.
- Wireless sensor data transmission.
- Real-time activity monitoring.
- Automatic audible alert.
- Cloud-based data visualization.
- Easy integration with additional IoT sensors.

## Limitations

- Activity classification depends on the sensor position and threshold calibration.
- DHT11 measures ambient temperature, not body temperature.
- The system does not directly measure heart rate, calories burned or medical fitness.
- Network availability is required for cloud monitoring.

## Conclusion

The Smart Fitness Activity Monitoring System demonstrates how IoT technology and motion sensors can be combined to estimate physical activity and monitor environmental conditions.

By using NodeMCU ESP8266, MPU6050, DHT11 and KiwisIoT, the project provides a simple and effective educational prototype for movement monitoring and cloud-based data visualization.

The system can be further improved by introducing advanced activity recognition algorithms, data logging and additional wearable sensors.

**Safety Note:** This project is intended for educational and experimental purposes. Its movement classifications are not medically validated and should not be used for clinical fitness or health decisions.

#Project Link:Project Link:https://www.hackster.io/prakatheesh2105/iot-based-railway-crossing-monitoring-esp8266-kiwisiot-840146

Web Links
KiwisIoT Platform: https://kiwisiot.in/
KiwisIoT Projects: https://github.com/Kiwistron/KiwisIoT-Projects

Web Links
KiwisIoT Platform: https://kiwisiot.in/
KiwisIoT Projects: https://github.com/Kiwistron/KiwisIoT-Projects
