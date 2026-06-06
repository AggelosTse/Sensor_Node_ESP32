# ESP32-C6 Low-Power Sensor Node

Low-power environmental sensor node based on the **ESP32-C6** microcontroller. The node periodically collects temperature and humidity data from a **DHT11** sensor and wirelessly transmits the telemetry package to a central server. 

## Features

- **Low-Power Architecture:** Fully optimized for battery-operated deployment utilizing deep-sleep cycles to minimize power consumption between scheduled transmissions.
- **Data Normalization (EMA Filter):** Applies an **Exponential Moving Average (EMA)** algorithm to smooth raw sensor readings, mitigating signal noise and hardware polling fluctuations before data transmission.
- **Environmental Telemetry:** Continuous monitoring of ambient Temperature and Relative Humidity via a digital single-bus DHT11 sensor.
