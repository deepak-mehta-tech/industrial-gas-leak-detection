# Hardware Components

The following components are used in the Industrial Gas Leak Detection and Alert System.

| No. | Component | Quantity | Purpose |
|---|---|---:|---|
| 1 | STM32 Black Pill | 1 | Main controller for sensor data acquisition, processing and local alert control. |
| 2 | ESP8266 NodeMCU | 1 | Provides Wi-Fi connectivity and MQTT-based communication. |
| 3 | MQ-2 Gas Sensor | 2 | Used for detecting combustible gases such as LPG, propane, butane and smoke. |
| 4 | MQ-4 Gas Sensor | 2 | Used for methane detection. |
| 5 | DHT22 Sensor | 1 | Measures ambient temperature and relative humidity. |
| 6 | Relay Module | 1 | Controls the exhaust fan through relay switching. |
| 7 | Exhaust Fan | 1 | Provides ventilation when configured critical conditions are detected. |
| 8 | Buzzer | 1 | Generates audible warning signals. |
| 9 | LED Indicators | 4 | Provide visual indication of system conditions. |
| 10 | FTDI Module | 1 | Provides USB-to-serial interfacing for programming or debugging, as applicable. |
| 11 | Power Supply | As required | Provides the required electrical power to the system. |
| 12 | Jumper Wires | As required | Used for electrical connections between components. |
| 13 | Breadboard | As required | Used for circuit prototyping and component connections. |

## Controller Description

### STM32 Black Pill

- Reads analog outputs from four MQ-series gas sensors.
- Processes gas sensor readings and calculates approximate concentration values.
- Reads temperature and humidity from DHT22.
- Controls the buzzer, LED indicators and relay.
- Transmits sensor data and output status to ESP8266 through UART.

### ESP8266 NodeMCU

- Receives sensor data from STM32 using SoftwareSerial.
- Connects to a Wi-Fi network.
- Publishes received sensor readings and output status to an MQTT broker.

## Sensor Connections

| Sensor | STM32 Pin |
|---|---|
| MQ-2 Sensor 1 | PA1 |
| MQ-2 Sensor 2 | PA0 |
| MQ-4 Sensor 1 | PA6 |
| MQ-4 Sensor 2 | PA7 |
| DHT22 | PA8 |

## Output Connections

| Output Device | STM32 Pin |
|---|---|
| Relay Module | PC14 |
| LED 1 | PB12 |
| LED 2 | PB13 |
| LED 3 | PB14 |
| LED 4 | PB15 |
| Buzzer | PA15 |

## Communication Connections

| STM32 | ESP8266 NodeMCU |
|---|---|
| PA9 (TX) | D7 (RX) |
| PA10 (RX) | D8 (TX) |
| GND | GND |

UART communication is configured at 9600 baud.

## Note

The BME280 sensor interface is present in the STM32 source code, but its initialization and reading functions are commented out in the submitted firmware.
