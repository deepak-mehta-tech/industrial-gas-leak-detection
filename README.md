# Industrial Gas Leak Detection and Alert System using STM32, ESP8266 and MQTT

## Project Overview

This project presents an IoT-based Industrial Gas Leak Detection and Alert System designed to monitor hazardous gas levels and environmental conditions.

The system uses an STM32 Black Pill as the main controller to process readings from multiple gas sensors and a DHT22 temperature and humidity sensor. An ESP8266 NodeMCU provides Wi-Fi connectivity and MQTT communication for remote monitoring.

When configured detection thresholds are exceeded, the system activates local warning mechanisms, including a buzzer, LED indicators and a relay-controlled exhaust fan. Sensor readings and system status are transmitted to an MQTT broker for remote monitoring through a mobile application.

## Features

- Monitoring using two MQ-2 and two MQ-4 gas sensors.
- Temperature and humidity monitoring using DHT22.
- STM32-based sensor data processing and threshold detection.
- UART communication between STM32 and ESP8266.
- Wireless data transmission using ESP8266 Wi-Fi.
- MQTT-based remote monitoring.
- Relay-controlled exhaust fan.
- Audible alerts using a buzzer.
- Visual alerts using LED indicators.
- Mobile monitoring interface using MIT App Inventor.

## System Architecture

```text
             MQ-2 Sensors (2)
             MQ-4 Sensors (2)
                DHT22
                  |
                  v
           STM32 Black Pill
            (Main Controller)
                  |
                  | UART - 9600 baud
                  v
           ESP8266 NodeMCU
                  |
                  | Wi-Fi
                  v
              MQTT Broker
                  |
                  v
          MIT App Inventor App


       STM32 Local Outputs:
          - Relay-controlled Fan
          - Buzzer
          - LED Indicators
```

## Hardware Components

| Component | Quantity |
|---|---:|
| STM32 Black Pill | 1 |
| ESP8266 NodeMCU | 1 |
| MQ-2 Gas Sensor | 2 |
| MQ-4 Gas Sensor | 2 |
| DHT22 Sensor | 1 |
| Relay Module | 1 |
| Exhaust Fan | 1 |
| Buzzer | 1 |
| LED Indicators | 4 |
| FTDI Module | 1 |
| Power Supply | As required |
| Jumper Wires | As required |
| Breadboard | As required |

Refer to [components_list.md](hardware/components_list.md) for details.

## Software and Technologies

- Arduino IDE
- STM32 Arduino Core
- ESP8266 Arduino Core
- Embedded C/C++ (Arduino framework)
- UART Serial Communication
- Wi-Fi
- MQTT Protocol
- PubSubClient Library
- MIT App Inventor

Refer to [libraries_required.md](code/libraries_required.md) for the software and library requirements.

## Project Images

### System Architecture

![System Block Diagram](images/block_diagram.jpg)

### Circuit Diagram

![Circuit Diagram](images/circuit_diagram.jpg)

### Hardware Prototype

![1](images/prototype_1.jpg)

![2](images/prototype_2.jpg)

![3](images/prototype_3.jpg)

### Hardware Components

**STM32 Black Pill Controller**

![STM32 Controller](images/stm32_controller.jpg)

**ESP8266 NodeMCU**

![ESP8266 NodeMCU](images/esp8266_nodemcu.jpg)

**MQ-2 Gas Sensor**

![MQ-2 Sensor](images/mq2_sensor.jpg)

**MQ-4 Gas Sensor**

![MQ-4 Sensor](images/mq4_sensor.jpg)

**DHT22 Temperature and Humidity Sensor**

![DHT22 Sensor](images/dht22_sensor.jpg)

**DHT22 Temperature and Humidity Sensor**

![FTDI Module](images/ftdi_module.jpg)

### Sensor Connections

![Sensor Connections](images/sensor_connections.jpg)

### MIT App Inventor

![Interface](images/interface.jpg)

## Working Principle

### 1. Gas Detection

Two MQ-2 sensors monitor combustible gases such as LPG, propane, butane and smoke, while two MQ-4 sensors are used for methane detection.

The STM32 reads the analog sensor outputs, calculates approximate gas concentration values using the configured sensor parameters and averages the readings from the corresponding sensor pairs.

### 2. Environmental Monitoring

The DHT22 sensor measures ambient temperature and relative humidity.

The STM32 evaluates these readings against the configured temperature and humidity thresholds.

### 3. Local Alert Mechanism

The STM32 controls the following output devices:

- Buzzer: Generates different alert patterns depending on the detected condition.
- LEDs: Provide visual indications of gas and environmental conditions.
- Relay: Activates the exhaust fan when the configured critical thresholds are exceeded.

### 4. Wireless Communication

The STM32 transmits the sensor readings and output status to the ESP8266 through UART at 9600 baud.

The ESP8266 receives the data, processes the incoming values and publishes the information to an MQTT broker over Wi-Fi.

### 5. Remote Monitoring

The MQTT broker receives the published sensor information, allowing the mobile monitoring interface developed using MIT App Inventor to receive project updates.

## Hardware Connections

### STM32 Pin Configuration

| Device | STM32 Pin |
|---|---|
| MQ-2 Sensor 1 | PA1 |
| MQ-2 Sensor 2 | PA0 |
| MQ-4 Sensor 1 | PA6 |
| MQ-4 Sensor 2 | PA7 |
| DHT22 Data | PA8 |
| UART RX (Serial1) | PA10 |
| UART TX (Serial1) | PA9 |
| Relay Module | PC14 |
| LED 1 (MQ-2) | PB12 |
| LED 2 (MQ-4) | PB13 |
| LED 3 (Temperature) | PB14 |
| LED 4 (Defined in Code) | PB15 |
| Buzzer | PA15 |
| I2C SCL (reserved) | PB6 |
| I2C SDA (reserved) | PB7 |

### ESP8266 Pin Configuration

| Function | NodeMCU Pin |
|---|---|
| UART RX from STM32 | D7 |
| UART TX to STM32 | D8 |

The ESP8266 uses SoftwareSerial for communication with the STM32.

## MQTT Configuration

- **Broker:** broker.mqtt.cool
- **Port:** 1883
- **Topic:** sensor/data
- **Client ID:** MITAppClient1

The ESP8266 NodeMCU transmits sensor readings and system status
to the MQTT broker over Wi-Fi for remote monitoring through
the MIT App Inventor application.

The ESP8266 NodeMCU sends sensor readings to the MQTT broker
through Wi-Fi for remote monitoring using the MIT App Inventor application.

## Repository Structure

```text
industrial-gas-leak-detection/
│
├── README.md
│
├── code/
│   ├── STM32/
│   │   └── stm32_gas_detection.ino
│   │
│   ├── ESP8266/
│   │   └── esp8266_mqtt_gateway.ino
│   │
│   └── libraries_required.md
│
├── hardware/
│   └── components_list.md
│
├── images/
│   ├── prototype_1.jpg
│   ├── prototype_2.jpg
│   ├── prototype_3.jpg
│   ├── stm32_controller.jpg
│   ├── esp8266_nodemcu.jpg
│   ├── mq2_sensor.jpg
│   ├── mq4_sensor.jpg
│   ├── dht22_sensor.jpg
│   ├── ftdi_module.jpg
│   ├── sensor_connections.jpg
│   └── interface.jpg
│
└── certificates/
    └── second_place_certificate.jpg
```

## Limitations

- MQ-series sensor readings depend on calibration and environmental conditions.
- The calculated gas concentrations are approximate and should not be treated as certified measurement values.
- The system is an academic prototype and is not a certified industrial safety instrument.
- Remote monitoring depends on Wi-Fi and MQTT broker availability.

## Project Details

- **Academic Semester:** Semester 5
- **Institution:** Thadomal Shahani Engineering College (TSEC)
- **University:** University of Mumbai
- **Project Category:** Academic Project

## Achievement

Secured **2nd Place** for this project at the college project competition.

![Certificate](certificate/second_place_certificate.jpg)

## Team Members

- Deepak Mehta
- Karan Mondal
- Divyansh Nagarkar



