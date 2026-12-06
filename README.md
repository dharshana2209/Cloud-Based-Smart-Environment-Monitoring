 ## Cloud-Based Smart Environment Monitoring and Alert System

## Project Overview

The Cloud-Based Smart Environment Monitoring and Alert System is an IoT-based project developed using ESP32. It monitors temperature and human presence and provides remote monitoring through the Adafruit IO cloud platform.

The system uses MQTT communication to transfer sensor data and generate audio-visual alerts based on predefined conditions.

## Objectives

- Monitor environmental temperature and human presence.
- Transfer sensor data to the cloud.
- Enable remote monitoring through an Adafruit IO dashboard.
- Control the alert system using a cloud-based master switch.
- Generate alerts using an LED and buzzer.

 ## Hardware Requirements

- ESP32 Development Board
- DHT11 Temperature Sensor
- Push Button / Touch Sensor
- LED
- Buzzer
- Connecting Wires
- Breadboard / IoT Trainer Kit

## Software and Technologies

- Arduino IDE
- Embedded C (Arduino Framework)
- Adafruit IO
- MQTT Protocol
- Wi-Fi
- Wokwi Simulation

## System Architecture

The system consists of three functional nodes:

1. **Sensor Node:** Collects temperature and presence data and publishes the readings to Adafruit IO.
2. **Control Node:** Receives the cloud-based master switch command and manages alert system control.
3. **Alert Node:** Monitors the relevant cloud feed values and activates the LED and buzzer when abnormal conditions are detected.

## Working Principle

1. ESP32 establishes Wi-Fi connectivity.
2. The Sensor Node collects temperature and presence information.
3. Sensor data is published to Adafruit IO through MQTT.
4. The Control Node receives the master switch status.
5. The Alert Node checks the sensor and control values.
6. When the system is enabled and abnormal conditions are detected, the LED and buzzer are activated.
7. The readings and system status can be monitored through the cloud dashboard.

## Project Outcome

The project demonstrates the integration of embedded systems, sensor interfacing, wireless communication and cloud-based IoT monitoring for environmental monitoring and alert generation.


## Project Demonstration

### 1. Adafruit IO Dashboard
![Dashboard](dashboard%20view.jpeg)

### 2. ESP32 Trainer Kit
![ESP32 Board](esp-32board.jpeg)

### 3. Final Project Output
![Project Result](result_project.jpeg)


### 4. Project Demonstration Video

[▶ Watch the Project Demonstration on YouTube](https://youtu.be/CydrrLtwjy0)



## System Architecture

```mermaid
flowchart TD
    A["Sensor Node (ESP32)"] --> B["Temperature Sensor (DHT11)"]
    A --> C["Presence Detection"]
    A --> D["Wi-Fi / MQTT"]
    D --> E["Adafruit IO Cloud"]

    F["Control Node (ESP32)"] <--> E
    G["Alert Node (ESP32)"] <--> E

    G --> H["LED Indicator"]
    G --> I["Buzzer Alert"]

    E --> J["Cloud Dashboard"]
``` 

## Future Enhancements

- **Mobile Application:** Develop a mobile app to monitor temperature and presence remotely.
- **Additional Sensors:** Integrate smoke, gas, humidity, and air-quality sensors.
- **Real-Time Notifications:** Send alerts through mobile notifications or email.
- **Data Analytics:** Store historical sensor data and analyze environmental changes.
- **Energy Efficiency:** Optimize the system to reduce power consumption.
- **Scalability:** Expand the system to monitor multiple rooms or buildings.



