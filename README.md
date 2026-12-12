# NodeMCU Meteorological Device (Socket Programming)

An embedded **meteorological monitoring project** built around a **NodeMCU (ESP8266)** board that measures wind speed via a **DC motor anemometer** (electromagnetic generator principle) alongside **temperature and humidity** from a **DHT sensor**, transmitting telemetry over **TCP Socket Programming**.

## Physics & System Overview

1. **Wind Speed via DC Motor Generator Effect:** Airflow spins the attached wind blade/rotor on the DC motor shaft. Rotating the armature coils within the motor's magnetic field induces a measurable voltage/signal proportional to rotational speed, which is calibrated to estimate wind speed. 
2. **Temperature & Humidity Sensing:** A **DHT** sensor (e.g., DHT11 / DHT22) measures ambient temperature and relative humidity.
3. **Socket Programming Telemetry:** The **NodeMCU** connects over Wi-Fi and streams formatted sensor packets via **TCP sockets** to a host/server for live monitoring, logging, or further analysis.

## Hardware & Connections

Update the pins below to match your exact circuit:

| Component | Function | NodeMCU Pin | Notes |
| :--- | :--- | :--- | :--- |
| **NodeMCU (ESP8266)** | Wi-Fi microcontroller & socket client | Board | `3.3V` logic level |
| **DC Motor + Wind Blade** | Wind speed generator / sensor | `A0` (via voltage divider / protection) | Protect `A0` from >`3.3V` spikes |
| **DHT Sensor (DHT11/DHT22)** | Temperature & humidity | Digital GPIO (e.g., `D4` / `GPIO2`) + `3.3V` + `GND` | Include pull-up if using bare sensor |

## Architecture Flow

```text
[Wind Blade + DC Motor] --(Induced Signal / ADC)--> [NodeMCU ESP8266] --(Wi-Fi TCP Socket)--> [Socket Server / Host]
[DHT Sensor] ------------(Digital Data)---------> [NodeMCU ESP8266]
