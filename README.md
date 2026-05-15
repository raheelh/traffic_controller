
# Smart Traffic Intersection Controller

A real-time traffic intersection management system that safely coordinates vehicle flow, pedestrian requests, and emergency vehicle prioritization.

## Overview

This project implements a Smart Traffic Intersection Controller that manages multiple concurrent inputs and events:

- **Vehicle Detection**: Monitors vehicle presence at intersection approaches
- **Pedestrian Interface**: Handles pedestrian crossing requests
- **Emergency Response**: Prioritizes emergency vehicles with immediate signal override
- **Traffic Optimization**: Coordinates traffic light state based on conditions
- **Event Logging**: Records all significant system events

The system uses task-based architecture with synchronization mechanisms to ensure safe, deterministic operation.

## Project Structure

- **src/main.c** — Main application and task implementation
- **include/system_config.h** — Configuration parameters and constants
- **DESIGN.md** — Detailed architecture and task design documentation

## Building the Project

### Prerequisites

- CMake 3.10 or later
- GCC or compatible C compiler
- Ninja build system (or Make)

### Build Steps

```bash
cd build
cmake ..
cmake --build .
```

### Running

The compiled executable simulates the traffic controller:

```bash
./rtos_traffic_controller
```

## Build Notes

This is a simulation-based implementation for demonstration and development purposes.

To deploy on embedded hardware:
1. Install FreeRTOS or compatible RTOS
2. Add MCU HAL drivers for GPIO and timers
3. Configure system timer tick interrupt
4. Build with appropriate ARM toolchain or vendor IDE

Supported target platforms include STM32, ESP32, Raspberry Pi Pico, TI Tiva, and NXP microcontrollers.

## Flow

1. Vehicle detected at intersection
2. Vehicle sensor task sends detection event to coordinator
3. Traffic control task updates signal state
4. Pedestrian requests are held pending until safe crossing window
5. Emergency vehicle detection triggers immediate signal override
6. Logger task records all events with timestamps

