# FallGuard – Arduino-Based Smart Fall Detection System

**An IoT-based safety system that detects potential falls using motion sensing and provides emergency alerts through GSM communication.**

## Project Overview

FallGuard is an embedded systems project developed to identify potential accidental falls using an MPU6050 accelerometer and gyroscope.

The Arduino UNO processes real-time motion data and checks for a free-fall event followed by a sudden impact. When the detection conditions are satisfied, the system activates an audible buzzer and sends an emergency SMS through the SIM800L GSM module.

## Hardware Requirements

| Component | Purpose |
|---|---|
| Arduino UNO | Main controller |
| MPU6050 | Motion and acceleration sensing |
| SIM800L | GSM communication |
| Active Buzzer | Audible emergency alert |
| Power Supply | Circuit power |

## Detection Algorithm

- Free-fall threshold: 4.0 m/s²
- Impact threshold: 22.0 m/s²
- Detection window: 1.2 seconds
- Buzzer duration: 3 seconds

## System Workflow

1. Monitor acceleration continuously.
2. Identify a possible free-fall event.
3. Check for a sudden impact within the detection window.
4. Activate the buzzer.
5. Send an emergency SMS using SIM800L.

## Software and Libraries

- Arduino IDE
- Embedded C/C++
- Adafruit MPU6050
- Adafruit Unified Sensor
- SoftwareSerial

## Repository Structure

```text
FallGuard/
├── Code/
│   └── FallGuard.ino
├── Images/
├── Circuit_Diagram/
├── Documentation/
├── README.md
├── LICENSE
└── .gitignore
```

## Applications

- Elderly care
- Personal safety monitoring
- Assisted living systems
- Healthcare monitoring

## Future Scope

- GPS-based location sharing
- Improved fall detection algorithms
- Mobile application integration
- Emergency contact management
- False-positive reduction

## Disclaimer

This is an educational prototype. It is not a certified medical or emergency safety device.

## Author

Developed as an embedded systems and IoT project.
