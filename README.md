# Electric Vehicle Wireless Charging Station

## Overview
A prototype wireless charging system for Electric
Vehicles based on inductive coupling.

The system consists of a transmitter circuit and
a receiver circuit. Electrical power is transferred
through electromagnetic induction without a direct
wired connection between the coils.

## Hardware Components
- ATmega328P Microcontroller
- Transmitter Coil
- Receiver Coil
- High-frequency Power Circuit
- Rectifier Circuit
- Voltage Regulator
- Relay Module
- Ultrasonic Sensor
- 16x2 LCD Display
- Battery

## Working Principle
1. The vehicle is detected at the charging station.
2. The ATmega328P controls transmitter activation.
3. The transmitter circuit generates an alternating
   magnetic field through the transmitter coil.
4. The receiver coil captures the magnetic energy.
5. The induced AC is rectified and regulated.
6. The resulting DC output is used for battery charging.

## Software
- Arduino IDE
- Embedded C / Arduino C++

## Controller
ATmega328P

## Project Category
Embedded Systems / Wireless Power Transfer

## Applications
- Electric Vehicle Wireless Charging
- Contactless Power Transfer
- Wireless Charging Infrastructure

## Future Improvements
- Battery voltage and current monitoring
- Charging efficiency measurement
- Temperature monitoring
- Foreign object detection
- Improved power control and battery protection
