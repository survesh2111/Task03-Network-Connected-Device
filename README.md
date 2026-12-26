Task 03 – Network Connected Device

Project Overview

This project demonstrates an ESP32-based network-connected sensor device using WiFi and MQTT. It reads temperature and humidity from a DHT22 sensor and publishes the readings to an MQTT broker.

The project was developed and tested using the Wokwi simulator.

Components Used

- ESP32
- DHT22 Temperature and Humidity Sensor
- Push Button
- Wokwi Simulator

Software and Libraries

- Arduino C++
- WiFi.h
- PubSubClient.h
- DHTesp.h
- Wokwi

Working Principle

1. ESP32 connects to WiFi.
2. DHT22 reads temperature and humidity every 5 seconds.
3. Sensor readings are published to an MQTT broker.
4. When the network is disconnected, readings are stored in a local buffer.
5. When the network reconnects, buffered readings are automatically published.

MQTT Configuration

- Broker: broker.hivemq.com
- Port: 1883
- Topic: task03/networkdevice/sensor
- Protocol: MQTT

Offline Buffering

A pushbutton is used to simulate network disconnection.

When pressed:

- Network connection is disconnected.
- Sensor readings continue.
- Readings are stored in a buffer.

When released:

- WiFi reconnects.
- MQTT reconnects.
- Buffered readings are transmitted.

Expected Output

Temperature: 24.0°C
Humidity: 40.0%

Example MQTT message:

"{"temperature":24.0,"humidity":40.0}"

Project Requirements Demonstrated

- WiFi connectivity
- MQTT data publishing
- Automatic reconnection
- Offline data buffering
- Buffered data transmission after reconnection

Simulation

Developed and tested using Wokwi ESP32 simulation.

Author

ECE Student – Embedded Systems & IoT Project
