# Keyora V3.0 Firmware Architecture

## 1. Runtime flow

```text
Power On
   |
   v
setup()
   |
   +--> Serial
   +--> Configuration
   +--> OLED initialization
   +--> Button initialization
   +--> Storage initialization
   +--> Wi-Fi initialization
   +--> HTTP server initialization
   |
   v
loop()
   |
   +--> Read buttons
   +--> Handle HTTP requests
   +--> Update application state
   +--> Update face animation
   +--> Update battery status
   +--> Render OLED only when dirty
   |
   +---------- repeat
```

The diagram describes the target design. The current source is only a minimal boot scaffold.

## 2. Logical modules

| Module | Responsibility |
|---|---|
| Main | Startup and main-loop coordination |
| Config | Project constants and verified hardware configuration |
| Input | Four-button scanning and debounce |
| Display | SSD1306 initialization and rendering |
| UI | Screens, navigation and display state |
| Faces | Built-in expressions and external face-pack selection |
| Games | Snake and Reaction game logic |
| Wi-Fi | STA connection and AP fallback |
| Web | HTTP routes, request validation and API responses |
| Storage | LittleFS files and face-pack access |
| Settings | Small persistent settings through Preferences/NVS |
| Battery | ADC sampling and battery status calculation |

Implement modules only when their requirements and hardware dependencies are confirmed. Keep OLED drawing inside the display/UI rendering path; HTTP handlers update application state and set a display-dirty flag.

## 3. Wireless data flow

```text
Phone Browser
     |
   Wi-Fi
     |
ESP32-C3 HTTP Server
     |
Validate Request
     |
Update Application State
     |
Set Display Dirty
     |
Main Loop Renderer
     |
I2C Bus
     |
SSD1306 OLED
```

Use HTTP REST and JSON for small commands/settings. Use multipart/form-data for face-pack upload. Store uploaded packs locally and render them on the device; do not stream every animation frame from the phone.

## 4. Network policy

1. Attempt STA connection using saved credentials.
2. If connection fails within the configured timeout, start a password-protected Keyora AP.
3. The phone opens the device's local web interface.
4. Do not require cloud services or internet access.

## 5. Memory policy

- OLED framebuffer for 128×64 monochrome output is 1024 bytes.
- Keep transient buffers small and bounded.
- Store face packs in LittleFS after flash partition sizing is verified.
- Read only the required frame data.
- Measure heap under Wi-Fi, web requests and upload load.

## 6. Hardware assumptions

The board is an ESP32-C3 Super Mini development board, not a bare ESP32-C3 chip. Exact board revision, exposed GPIO, flash size, OLED wiring and battery circuit are not yet verified. No pin map in this document should be treated as a wiring instruction.
