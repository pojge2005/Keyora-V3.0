# Keyora V3.0 — MVP Scope and Development Rules

**Status:** Requirements baseline  
**Project:** Keyora V3.0  
**Target:** ESP32-C3 Super Mini + SSD1306 128x64 OLED  
**Firmware:** C++ / Arduino / PlatformIO

This document records the agreed V3.0 product scope separately. It does not replace or modify existing project documentation.

## 1. Product goal

Build a small, responsive smart keychain with a useful OLED interface, physical-button navigation, a small number of games, customizable face assets, local wireless configuration, and battery monitoring.

**Main rule:** Keep the core firmware small. Add optional content only when needed.

## 2. Core features retained

- Home screen with clock, active face, and battery indicator.
- Four-button navigation: Previous, Next, Select, Back.
- Face rendering with a small default set of expressions.
- Two lightweight built-in games: Snake and Reaction.
- Basic battery voltage monitoring.
- Display timeout and wake-up behavior.
- Local settings storage.

## 3. New V3.0 capabilities

- Wi-Fi support in Station (STA) and Access Point (AP) modes.
- Automatic connection policy: try saved STA credentials first; start the Keyora AP if connection fails.
- A local web app for device configuration, face-pack upload/selection, and battery/status viewing.
- Upload optional face packs without reflashing the core firmware.
- Keep uploaded face assets separate from the firmware application.
- Provide a colorful web interface; the SSD1306 itself remains monochrome.

The web app is for configuration and customization. Physical buttons remain the primary controls for everyday device operation.

## 4. Minimal functional requirements

### Home screen and navigation
- Show a default face, clock, and battery status.
- Support navigation and selection using the four physical buttons.
- Keep input handling responsive and non-blocking.

### Faces and optional assets
- Keep the face-rendering engine and a small default face set in firmware.
- Accept additional face packs through the local web app.
- Validate file format, dimensions, and size before accepting an upload.
- Store optional assets in a separate filesystem partition where flash layout permits.
- Load only the active face or required animation frames into RAM.
- Recover safely from missing, corrupt, or unsupported assets.

### Games
- Include Snake and Reaction in the core firmware.
- Keep game logic local and independent of network availability.
- Do not add more games to the MVP.

### Wireless and web app
- Attempt STA connection using previously saved credentials.
- If STA connection fails, provide a Keyora AP for local access and configuration.
- Start a local web server in the active connection mode.
- Provide face upload/selection, Wi-Fi configuration, display settings, and device/battery status.
- Do not require cloud services, accounts, or internet access.
- Do not require simultaneous AP+STA operation in the first implementation.

### Battery and display power
- Measure battery voltage only through a verified, electrically safe measurement circuit.
- Calibrate percentage against measured battery voltage before displaying it.
- Show low-battery status and expose readings in the web app.
- Support display timeout and button-based wake-up.
- Battery charging and over-discharge protection must be handled by suitable hardware; firmware monitoring is not a substitute.

## 5. What not to do in V3.0

- Do not add features outside this agreed MVP without reviewing their value and cost.
- Do not build a cloud backend, user accounts, or remote internet control.
- Do not add Bluetooth or OTA updates to the initial release.
- Do not add deep sleep before the basic device behavior is stable.
- Do not add a large game library or a complex animation framework.
- Do not load all face packs or animation frames into RAM.
- Do not add unnecessary libraries, background tasks, RTOS tasks, event buses, or abstraction layers.
- Do not use blocking delays for routine UI, input, animation, or network handling.
- Do not write settings to NVS continuously.
- Do not update the OLED when nothing needs to change.
- Do not duplicate peripheral ownership or initialize the OLED in multiple modules.
- Do not guess GPIO assignments, battery-divider values, charging signals, or board configuration.
- Do not claim performance or hardware verification without measurements and tests.

## 6. Performance and code rules

- Use one straightforward main loop for the initial release.
- Use non-blocking, time-based updates (for example, millis() scheduling).
- Keep each loop operation short and bounded.
- Render only when the screen is dirty or an animation frame is due.
- Keep buffers and uploaded asset sizes bounded.
- Load only the content needed for the current screen.
- Save persistent settings only when values change.
- Keep hardware access in the relevant driver; avoid duplicate ownership.
- Track free heap, minimum free heap, firmware size, filesystem usage, and reset/crash behavior during testing.
- Test each milestone before adding the next one.

## 7. Suggested implementation order

1. Verify the exact board, OLED wiring, buttons, and power circuit.
2. Implement OLED startup, home screen, and four-button navigation.
3. Implement the default face renderer and simple expressions.
4. Integrate Snake and Reaction.
5. Implement STA connection, AP fallback, and local web-server access.
6. Implement safe face-pack upload, storage, and selection.
7. Add battery calibration, dashboard status, and display timeout.
8. Run memory, responsiveness, connectivity, and hardware tests.

## 8. MVP acceptance checklist

- [ ] Device boots reliably and displays the home screen.
- [ ] All four buttons navigate and select correctly.
- [ ] Face rendering and default expressions work.
- [ ] Snake and Reaction work without network access.
- [ ] A valid face pack can be uploaded and selected without reflashing.
- [ ] Invalid or oversized uploads are rejected safely.
- [ ] STA connects with saved credentials.
- [ ] AP fallback is available when STA connection fails.
- [ ] Local web app works without cloud access.
- [ ] Web app shows device and calibrated battery status.
- [ ] Display timeout and button wake-up work.
- [ ] RAM, flash, and responsiveness are measured on the target hardware.

## 9. Hardware items still requiring verification

- Exact ESP32-C3 Super Mini board revision and PlatformIO board definition.
- OLED I2C pins, address, and pull-up voltage.
- Four-button wiring and safe GPIO assignments.
- Battery measurement circuit and ADC calibration.
- Charger/protection board variant and charging-status signal availability.
- Flash partition capacity for firmware and optional face assets.

No GPIO map or electrical values are approved by this document. Confirm the actual hardware before assigning pins or connecting the battery measurement circuit.

---

**Scope control:** This document is the V3.0 MVP baseline. Any proposed addition must state its user benefit, flash/RAM impact, power impact, and test plan before implementation.
