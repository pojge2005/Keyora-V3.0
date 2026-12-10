# Keyora V3.0 Project Guide

## Product baseline

- Identity: Keyora V3.0 (successor to SmartKeychain V2.1/B3).
- MCU: ESP32-C3 Super Mini.
- Display: SSD1306 128x64 monochrome OLED over I2C.
- Framework: Arduino.
- Build system: PlatformIO.
- Language: C++.
- Serial monitor: 115200 baud.
- Timekeeping: software clock initially; RTC decision deferred.
- Power: battery monitoring and controlled display sleep; deep sleep deferred.
- Connectivity: no Wi-Fi, BLE, or OTA in initial scope.
- Input: four-button navigation concept carried forward from V2, pending hardware confirmation.

## Current repository structure

```text
Keyora-V3.0/
├── Agent.md
├── PROJECT.md
├── platformio.ini
├── include/
│   └── config.h
├── src/
│   └── main.cpp
└── docs/
    ├── architecture.md
    ├── hardware.md
    ├── gpio-map.md
    └── testing.md
```

## Architecture

Use a single main loop with short, non-blocking updates. Keep clear ownership between core, hardware drivers, UI, applications, storage, and power management.

- One OLED driver owns the SSD1306.
- Hardware drivers own GPIO and peripheral access.
- Button drivers emit events; they do not call UI methods.
- UI owns navigation and the active application.
- Applications own their own runtime state.
- Storage owns persistent settings and scores.
- Core coordinates lifecycle, state, and event dispatch.

See [docs/architecture.md](docs/architecture.md).

## Hardware requirements

GPIO assignments are not approved yet. The V2.1/B3 GPIO map is reference material only. Verify the exact ESP32-C3 Super Mini revision, board schematic, pin restrictions, battery circuit, and display module before wiring.

See:
- [Hardware requirements](docs/hardware.md)
- [GPIO map](docs/gpio-map.md)
- [Verification plan](docs/testing.md)

## V2 reuse strategy

Reuse proven V2 concepts where appropriate: four-button navigation, OLED UI, face animations, clock/timer/stopwatch/alarm, games, settings storage, and optional RGB feedback.

Do not copy V2 code without reviewing it. V2 had duplicate OLED initialization, incomplete power management, raw/un-calibrated battery ADC handling, placeholder UI screens, and incomplete application integration.

## Build

The current PlatformIO board identifier is provisional until checked against the exact Super Mini board revision.

```bash
pio run
```

Do not upload firmware or connect unverified hardware without explicit instruction.
