# Required Libraries and Software

## Development Environment

- Arduino IDE
- STM32 Arduino Core (STM32duino)
- ESP8266 Arduino Core

## STM32 Libraries

| Library | Purpose |
|---|---|
| Wire | I2C communication |
| Adafruit Unified Sensor | Sensor support |
| Adafruit BME280 | BME280 sensor library |
| DHT sensor library | DHT22 temperature and humidity readings |

## ESP8266 Libraries

| Library | Purpose |
|---|---|
| SoftwareSerial | UART communication with STM32 |
| ESP8266WiFi | Wi-Fi connectivity |
| PubSubClient | MQTT communication |

## Communication Protocols

- UART Serial Communication – STM32 to ESP8266 data transfer.
- Wi-Fi – Wireless network connectivity.
- MQTT – Sensor data transmission to the MQTT broker.

## Notes

- Wire and HardwareSerial are provided through the STM32 Arduino core.
- ESP8266WiFi and SoftwareSerial are provided through the ESP8266 Arduino core.
- PubSubClient must be installed in Arduino IDE.
- Adafruit Unified Sensor and Adafruit BME280 are included in the STM32 source code. However, BME280 initialization and reading functions are currently commented out.
- The DHT library is required for the DHT22 sensor.
