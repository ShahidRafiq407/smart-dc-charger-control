# Smart DC Charger Control Demonstrator

ESP32 firmware demo for a charger interface, with a status display and relay control driven by simulated electrical readings.

**Stage** · Firmware demonstrator

## System overview

```mermaid
flowchart TD
    n0["Simulated voltage and current"] --> n1["ESP32 charge state"]
    n1["ESP32 charge state"] --> n2["Relay command and LCD status"]
```

## Project notes

- The PlatformIO firmware models charging states with synthetic voltage and current values.
- The 3 kW label is a design target. The documented work covers the low-voltage control demonstrator.

## Components

| Component | Use | Verified model or detail |
| --- | --- | --- |
| ESP32 Dev Module | Runs the charger-state demonstrator | PlatformIO esp32dev target |
| I2C character LCD | Shows the selected state and simulated readings | Firmware configures address 0x27 and a 16 by 4 layout |
| Push button | Requests a state change | GPIO4 input |
| Relay command channel | Represents the load-side request | GPIO5 logic output |

## Pin assignments

| Board | Signal | Pin | Notes |
| --- | --- | --- | --- |
| ESP32 Dev Module | Start button | GPIO4 | Firmware button input. |
| ESP32 Dev Module | Charge relay command | GPIO5 | Logic output for a disconnected load test. |
| ESP32 Dev Module | I2C LCD SDA | GPIO21 | Explicit Wire initialization. |
| ESP32 Dev Module | I2C LCD SCL | GPIO22 | Explicit Wire initialization. |

## Setup and verification

1. Open the ESP32 PlatformIO project and build the demonstrator.
2. Power the controller over USB and exercise the button and display with the load stage disconnected.
3. Review the simulated voltage and current as the state changes.

## Configuration notes

- Pin source: src/main.cpp, SHA-256 prefix 5d65e4707315. The numerical readings are generated in firmware.

## Source files

- [source/firmware/platformio.ini](source/firmware/platformio.ini)
- [source/firmware/src/main.cpp](source/firmware/src/main.cpp)
- [source/platformio.ini](source/platformio.ini)
- [source/src/main.cpp](source/src/main.cpp)

## Release notes

- The released firmware logs its relay request and keeps the load interface high impedance. Voltage and current remain simulated.
