
# Non-Blocking Automatic Night Light using ESP32

## Project Overview

This project implements an automatic night light using
an ESP32 microcontroller and an LDR (Light Dependent
Resistor) sensor.

The system detects ambient light intensity and
automatically controls an LED.

This version uses non-blocking timing with millis()
instead of delay(), allowing multiple tasks to execute
at different intervals without stopping the main loop.

## Components Used

- ESP32 DevKit V1
- LDR / Photoresistor Sensor Module
- LED
- 220 Ohm Resistor
- Wokwi Simulator
- Arduino C++

## Circuit Connections

| Component | ESP32 Pin |
|-----------|-----------|
| LDR VCC | 3V3 |
| LDR GND | GND |
| LDR AO | GPIO 34 |
| LED Anode | GPIO 18 through 220 Ohm resistor |
| LED Cathode | GND |

## Working Principle

1. The LDR detects surrounding light intensity.
2. ESP32 reads the analog sensor value.
3. The sensor reading is compared against two thresholds.
4. If the reading exceeds 2600, the LED turns ON.
5. If the reading falls below 2300, the LED turns OFF.
6. The previous LED state is maintained between the thresholds.

## Non-Blocking Implementation

The project uses millis() for time-based task scheduling.

The delay() function has been completely removed
from the main loop.

Two independent tasks execute at different intervals:

| Task | Interval |
|------|----------|
| LDR Sensor Reading | 250 milliseconds |
| Serial Monitor Update | 1000 milliseconds |

### Why Non-Blocking Timing?

Using delay() stops the execution of the main loop
during the waiting period.

Using millis() allows the ESP32 to continuously
execute the main loop and check whether individual
tasks are ready to run.

This improves responsiveness and allows multiple
operations to run independently.

### Timing Technique

The program stores the previous execution time of
each task and compares it with the current millis()
value.

This allows periodic task execution without blocking.

## Software Requirements

- Wokwi ESP32 Simulator
- Arduino C++
- Web Browser

## How to Run

1. Open the project in Wokwi.
2. Load the ESP32 circuit.
3. Open sketch.ino.
4. Start the simulation.
5. Open the Serial Monitor.
6. Adjust the LDR illumination level.
7. Observe the LED response and serial output.

## Expected Output

- Dark environment: LED ON.
- Bright environment: LED OFF.
- Sensor readings update every 250 ms.
- Serial Monitor updates every 1000 ms.
- Main loop runs continuously without delay().

## Key Concepts Demonstrated

- Analog Sensor Interfacing
- GPIO Output Control
- Non-Blocking Programming
- millis()-Based Timing
- Periodic Task Scheduling
- Multiple Tasks at Different Rates
- Hysteresis-Based LED Control

## Why This Approach?

The millis()-based approach avoids blocking the
microcontroller while waiting for timed operations.

It provides a simple foundation for building more
complex embedded systems involving multiple sensors,
communication modules and actuators.

## Author

Your Name

## Simulation Platform

Wokwi

## Programming Language

Arduino C++
