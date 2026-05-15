
# RTOS Design Document

## System Overview

The Smart Traffic Controller is composed of multiple concurrent RTOS tasks.

+----------------------------+
| Emergency Detection Task   |
+----------------------------+
              |
              v
+----------------------------+
| Traffic Control Task       |
+----------------------------+
      ^             ^
      |             |
+------------+   +----------------+
| Vehicle    |   | Pedestrian     |
| Sensor     |   | Button Task    |
+------------+   +----------------+

              |
              v

+----------------------------+
| Logging Task               |
+----------------------------+

---

## Task Priorities

| Task | Priority | Reason |
|------|----------|--------|
| Emergency Vehicle Task | High | Safety critical |
| Traffic Controller Task | Medium | Controls outputs |
| Vehicle Sensor Task | Medium | Real-time sensing |
| Pedestrian Task | Medium | User interaction |
| Logger Task | Low | Non-critical |

---

## Synchronization

### Queue
Used to transfer events safely between tasks.

### Mutex
Protects shared logging output.

### Binary Semaphore
Used for emergency override signaling.

---

## Timing

Vehicle Sensor Task:
- Runs every 500ms

Pedestrian Task:
- Runs every 1000ms

Traffic Control Task:
- Event-driven

Logger Task:
- Runs every 2000ms

Emergency Task:
- Interrupt-like immediate response

---

## Safety Goals

- Prevent conflicting green lights
- Immediate emergency vehicle handling
- Avoid shared memory corruption
- Deterministic execution

