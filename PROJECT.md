# Keyora V3.0 Project Guide

## Current baseline

- MCU: ESP32-C3 DevKitM-1.
- Platform: PlatformIO with the Espressif32 platform.
- Framework: Arduino.
- Serial monitor: 115200 baud.
- Current source entry point: `src/main.cpp`.
- Shared configuration header: `include/config.h`.
- Display libraries currently configured: Adafruit GFX and Adafruit SSD1306.

## Current structure

```text
Keyora-V3.0/
├── Agent.md
├── platformio.ini
├── include/
│   └── config.h
└── src/
    └── main.cpp
```

## Development approach

1. Confirm the feature and expected behavior.
2. Check hardware requirements and pin assignments.
3. Design the simplest reliable implementation.
4. Implement only the required changes.
5. Build with PlatformIO.
6. Record physical test results separately from build results.

## Architecture guidance

Keep the firmware small and understandable. Add modules only when the code or hardware behavior justifies them. For example, create a dedicated driver when a peripheral has reusable setup, read, or error-handling logic.

Do not introduce a complex architecture, RTOS, event bus, dependency injection, or extra framework by default. Choose these only when a measured requirement makes them useful.

## Hardware safety

Confirm the exact board variant, pin mapping, operating voltage, current limits, and peripheral interface before wiring. Do not connect unknown voltage sources or drive loads directly from GPIO pins.

## Build

Use the existing PlatformIO environment:

```bash
pio run
```

For serial output:

```bash
pio device monitor --baud 115200
```

Do not flash firmware unless explicitly requested.
