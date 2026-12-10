# Keyora V3.0 — Development Rules

These rules apply to firmware, web assets, documentation and all development contributions.

## 1. Product constraints

- Build for the ESP32-C3 Super Mini development board.
- Use the 128×64 SSD1306 OLED and four physical buttons.
- Prototype on zero PCB / perfboard with hand wiring. Do not design a custom PCB.
- Keep the product minimal, responsive and power-conscious.
- Do not add features outside the agreed scope without discussing the benefit and resource cost.

## 2. Code standards

- Use PlatformIO with the Arduino framework.
- Prefer simple, readable C++ and small functions.
- Avoid unnecessary classes, layers, frameworks and dependencies.
- Keep hardware access, application state and display rendering clearly separated where useful.
- Do not add custom FreeRTOS tasks unless measurements show they are necessary.
- Avoid blocking delays in normal operation.
- Use non-blocking timing for buttons, animation and display updates.
- Do not redraw the OLED unless its content changes.

## 3. Memory and storage

- Treat ESP32-C3 RAM and flash as limited resources.
- Do not load an entire face library into RAM.
- Store web files and face packs in LittleFS after flash size and partition layout are confirmed.
- Load only the data needed for the current display frame.
- Bound upload size and process file uploads in chunks.
- Avoid repeated NVS writes; save settings only when they change.
- Measure free heap and largest free block during Wi-Fi and upload tests.

## 4. Wireless and web interface

- Use local HTTP REST APIs for the first implementation.
- The ESP32 hosts the web server; the phone browser is the client.
- Use JSON for small commands and settings.
- Use multipart/form-data for face-pack uploads.
- Validate all request data, IDs, lengths and file metadata.
- Protect the device access point with a password.
- Do not add MQTT, WebSocket or cloud dependencies without a demonstrated need.

## 5. Hardware safety

- Never invent GPIO assignments. Verify the exact board revision and pin capabilities first.
- Never connect a Li-ion cell directly to the 3.3V rail.
- Confirm battery cell count, charger/protection module and regulator path before wiring.
- Calculate and verify the battery ADC divider before connecting it.
- Check voltage levels, current limits, pull-ups and common ground.
- Distinguish a proposed circuit from a physically tested circuit.

## 6. Change and test policy

- Inspect existing files before editing.
- Make focused changes and preserve working behavior.
- Do not silently change the agreed feature scope.
- Build with PlatformIO after firmware changes when the toolchain is available.
- Report compile verification separately from hardware verification.
- Never claim code was built, flashed or tested unless it actually was.
- Do not flash or modify connected hardware without explicit instruction.

## 7. Deferred features

The following are deferred unless explicitly approved:
- OTA firmware updates
- Bluetooth
- Cloud backend or user accounts
- Deep sleep
- Additional games beyond Snake and Reaction
- Large animation libraries
- Custom PCB design
- Unnecessary background tasks

## 8. Documentation

- Keep source code and technical documentation in English.
- Update architecture and filesystem documentation when structure changes.
- Record unresolved assumptions instead of presenting them as facts.
- Keep credentials, Wi-Fi passwords, tokens and private data out of Git.
