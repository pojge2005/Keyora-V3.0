# Keyora V3.0 Architecture

## 1. Confirmed product decisions

- Controller: ESP32-C3 Super Mini.
- Display: SSD1306 128x64 monochrome OLED over I2C.
- Firmware: C++ with PlatformIO and Arduino framework.
- Timekeeping: software clock initially; evaluate RTC after requirements are defined.
- Power: battery voltage monitoring and controlled OLED sleep/off. Deep sleep is not in the initial scope.
- Connectivity: no Wi-Fi, BLE, or OTA in this release.
- Input: retain the four-button navigation concept from SmartKeychain V2, pending hardware confirmation.

## 2. Architecture

Use one main loop and non-blocking service updates. Do not add FreeRTOS tasks, an event bus, dependency injection, or extra frameworks without a measured need.

```text
main.cpp
  |
  +-- Core: lifecycle, state, event dispatch, timing
  |
  +-- Hardware: buttons, OLED, battery, RGB, optional buzzer
  |
  +-- UI: navigation, screens, face animation, renderer
  |
  +-- Apps: clock, alarm, timer, stopwatch, games
  |
  +-- Storage: settings and high scores (NVS)
  |
  +-- Power: battery policy and display timeout
```

## 3. Ownership rules

- Only the OLED driver initializes and writes to the SSD1306.
- Only hardware drivers access GPIO and peripheral interfaces.
- The button driver reports button events; it does not call UI methods.
- The UI owns navigation and selects the active application.
- Applications own their own state and expose small update/input interfaces.
- Storage owns persistent settings and score records.
- The core coordinates modules; it must not contain application-specific rendering.

## 4. Main-loop model

Each loop iteration should perform short, bounded work:

1. Read and debounce buttons.
2. Dispatch at most the available input event(s).
3. Update system and power state.
4. Update the active application and face animation.
5. Render only when the screen is dirty or an animation frame is due.
6. Save settings only when values change, not continuously.

Use unsigned elapsed-time checks with `millis()`. Avoid long `delay()` calls in normal operation.

## 5. System states

Initial states:

- BOOT: initialize and validate required hardware.
- ACTIVE: display and normal user interaction enabled.
- IDLE: no recent user input; timeout tracking active.
- DISPLAY_OFF: OLED display is blanked or put into its supported low-power mode.
- LOW_BATTERY: show a warning and apply a conservative display policy.
- ERROR: report a required subsystem failure and provide a recoverable state where possible.

Charging detection is not a guaranteed state: add it only if the selected charging circuit exposes a verified status output. Deep sleep is deferred.

## 6. Timekeeping

The initial software clock is suitable for elapsed-time features and user-set time during a powered session. It is not a persistent wall clock after complete power loss. Keep the clock interface independent so an RTC or time synchronization source can be added later without rewriting applications.

## 7. Display and UI

- Resolution: 128x64 monochrome.
- Use one renderer and one display instance.
- Render on state changes, input changes, and scheduled animation frames.
- Keep drawing code separate from application logic.
- Avoid repeated full-screen refreshes when the screen has not changed.

## 8. Storage

Use ESP32 Preferences/NVS for small persistent values such as user settings and game high scores. Validate loaded values and fall back to safe defaults. Avoid frequent writes to reduce flash wear.

## 9. Connectivity and security scope

No wireless connectivity is included in the initial V3 scope. Do not initialize Wi-Fi or BLE or add network-related dependencies. Revisit only if a concrete product requirement is approved.

## 10. Error handling

Required hardware initialization failures must be visible through serial diagnostics and a safe UI state when possible. Optional hardware failures should disable only the affected feature. Never report a hardware test as passed unless physically tested.

## 11. Deferred decisions

- RTC requirement and module selection.
- Deep sleep and wake-up behavior.
- BLE/Wi-Fi/OTA.
- Exact key mechanism and actuator driver, if applicable.
- Buzzer inclusion.
- Final GPIO assignments and battery sensing circuit.

These require confirmed product requirements and physical hardware details.
