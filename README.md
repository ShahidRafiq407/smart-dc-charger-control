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
