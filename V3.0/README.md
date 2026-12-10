# Keyora V3.0 Firmware

This directory is the dedicated firmware workspace for Keyora V3.0. It contains the PlatformIO project, application source, device configuration, web interface assets and architecture documentation.

## Hardware baseline

- ESP32-C3 Super Mini development board
- SSD1306 128×64 monochrome OLED
- Four physical push buttons
- Zero-PCB / perfboard prototype with hand wiring
- Battery and charging circuit: pending exact hardware verification

No custom PCB is planned for this prototype.

## Build environment

- PlatformIO
- Arduino framework
- ESP32-C3 target (board identifier is provisional until the exact board revision is confirmed)

## Build

Open this directory as the PlatformIO project, then run:

```sh
pio run
```

Upload only after confirming the exact board definition, wiring and GPIO map.

## Firmware scope

- OLED home screen and navigation
- Four-button input
- Lightweight face renderer and expressions
- Snake and reaction games
- Battery monitoring
- Wi-Fi STA connection with AP fallback
- Local HTTP web interface and REST API
- LittleFS storage for web assets and optional face packs
- Preferences/NVS for small settings

OTA, Bluetooth, cloud services, custom PCB design and deep sleep are not part of the initial implementation.

## Documentation

- [Architecture](docs/ARCHITECTURE.md)
- [Firmware and storage tree](docs/FILESYSTEM.md)
- [Development rules](RULES.md)

## Status

This is a structured firmware scaffold. Hardware pin assignments, battery measurement circuitry, flash partition sizing and face-pack format must be verified before implementing those parts.
