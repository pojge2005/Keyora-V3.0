# Keyora V3.0

Keyora V3.0 is the next iteration of the SmartKeychain embedded firmware.

## Baseline

- ESP32-C3 Super Mini
- SSD1306 128x64 monochrome OLED
- PlatformIO + Arduino framework + C++
- Software clock initially
- Battery monitoring and controlled display sleep
- No wireless connectivity in the initial scope

## Documentation

- [Project guide](PROJECT.md)
- [Agent rules](Agent.md)
- [Architecture](docs/architecture.md)
- [Hardware requirements](docs/hardware.md)
- [GPIO map](docs/gpio-map.md)
- [Verification plan](docs/testing.md)

## Build

The PlatformIO board identifier is provisional until the exact ESP32-C3 Super Mini revision is confirmed.

```bash
pio run
```

Do not upload until the board definition, GPIO map, and power wiring are verified.
