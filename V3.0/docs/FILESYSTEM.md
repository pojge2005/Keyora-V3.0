# Keyora V3.0 — Firmware and Filesystem Layout

## 1. Repository tree

```text
Keyora-V3.0/
├── Agent.md
├── PROJECT.md
├── README.md
├── docs/
│   ├── V3-MVP-SCOPE.md
│   ├── HARDWARE-BOM.md
│   ├── ESP32-C3-CAPABILITY-ANALYSIS.md
│   └── WIRELESS-WEB-COMMUNICATION.md
├── src/
├── include/
├── platformio.ini
└── V3.0/
    ├── README.md
    ├── RULES.md
    ├── platformio.ini
    ├── include/
    │   └── config.h
    ├── src/
    │   └── main.cpp
    ├── data/
    │   └── index.html
    └── docs/
        ├── ARCHITECTURE.md
        └── FILESYSTEM.md
```

## 2. Target firmware source layout

As modules are implemented, keep the source organized around these responsibilities:

```text
V3.0/
├── platformio.ini
├── include/
│   └── config.h
├── src/
│   ├── main.cpp
│   ├── input/
│   │   ├── buttons.h
│   │   └── buttons.cpp
│   ├── display/
│   │   ├── display.h
│   │   └── display.cpp
│   ├── ui/
│   │   ├── ui.h
│   │   └── ui.cpp
│   ├── faces/
│   │   ├── faces.h
│   │   └── faces.cpp
│   ├── games/
│   │   ├── snake.h
│   │   ├── snake.cpp
│   │   ├── reaction.h
│   │   └── reaction.cpp
│   ├── network/
│   │   ├── wifi_manager.h
│   │   ├── wifi_manager.cpp
│   │   ├── web_server.h
│   │   └── web_server.cpp
│   ├── storage/
│   │   ├── storage.h
│   │   └── storage.cpp
│   └── battery/
│       ├── battery.h
│       └── battery.cpp
├── data/
│   ├── index.html
│   ├── style.css
│   └── app.js
└── docs/
    ├── ARCHITECTURE.md
    └── FILESYSTEM.md
```

This is the planned organization, not a claim that all module files already exist. Add a module only when it is needed.

## 3. ESP32 flash filesystem

The physical flash layout is separate from the source-code tree. The intended logical storage is:

```text
ESP32-C3 Flash
├── Firmware application
├── NVS
│   └── Small settings and saved network configuration
└── LittleFS
    ├── Web interface
    │   ├── index.html
    │   ├── style.css
    │   └── app.js
    └── faces/
        ├── manifest.json
        └── <face-pack files>
```

Do not finalize partition sizes until the actual board flash capacity and firmware size are measured. OTA partitions are deferred.

## 4. Data ownership

- Firmware code owns hardware initialization and application logic.
- Display/UI code owns OLED drawing.
- Web handlers validate requests and update application state only.
- LittleFS owns static web assets and uploaded face-pack files.
- NVS/Preferences owns small persistent settings.
- Face rendering reads only the frame data needed at that time.

## 5. Naming and maintenance

- Use lowercase filenames and clear module names.
- Keep headers beside their implementation files.
- Do not create empty modules before implementation.
- Update this document when the real tree changes.
