# Keyora V3.0 — Wireless Web Communication

## 1. Purpose

This document defines how a phone browser communicates with the Keyora ESP32-C3 and how wireless commands update the 128×64 SSD1306 OLED.

The initial implementation is a local network feature. The ESP32-C3 hosts the web server; the phone browser is the client. Internet access and a cloud server are not required.

## 2. Selected stack

| Layer | Initial choice | Responsibility |
|---|---|---|
| Firmware | Arduino framework | Main application |
| Wi-Fi | ESP32 Arduino `WiFi.h` | AP and STA connectivity |
| HTTP server | Built-in `WebServer.h` | Receive browser requests |
| API data | ArduinoJson | Parse and produce small JSON messages |
| Web interface | HTML, CSS, JavaScript | Phone-based controls and status |
| OLED | Adafruit SSD1306 + Adafruit GFX | Render the monochrome display |
| Asset storage | LittleFS | Store web files and face-pack files |
| Settings | Preferences (NVS) | Store small persistent settings |
| Display link | I²C | Transfer pixels to the OLED |

Use HTTP REST for the first version. MQTT and WebSocket are not required for the MVP.

## 3. Network connection

The firmware will support two connection modes:

1. **STA mode:** attempt to connect to a saved Wi-Fi network.
2. **AP fallback:** if the saved network cannot be joined within a defined timeout, start the Keyora access point.

Only one mode is required at a time in the initial implementation. The phone connects to the Keyora AP or to the same LAN as the device in STA mode, then opens the device's local address.

The AP must use a password. Do not expose configuration or file-upload endpoints on an open network.

## 4. Request and display flow

Phone browser → local Wi-Fi → ESP32-C3 HTTP server → request validation → application state → display-dirty flag → main-loop renderer → I²C → SSD1306 OLED.

HTTP request handlers must not draw directly to the OLED. They should validate the request, update application state, and mark the display as needing a refresh. The normal display renderer remains the single owner of OLED drawing.

## 5. Initial API

| Method | Endpoint | Purpose |
|---|---|---|
| GET | `/api/status` | Read battery, active face and connection status |
| GET | `/api/faces` | List installed face packs |
| POST | `/api/faces/active` | Select an installed face |
| POST | `/api/faces/upload` | Upload a face-pack file |
| GET | `/api/settings` | Read device settings |
| POST | `/api/settings` | Update supported settings |

Example face-selection request:

```json
{
  "face_id": "robot_01"
}
```

The firmware must validate IDs, input lengths, file type, dimensions, frame count and total upload size. Reject malformed or oversized requests.

## 6. Face-pack transfer

Face packs are uploaded from the browser to the ESP32 using HTTP multipart/form-data. The ESP32 validates the upload and writes it to LittleFS in bounded chunks.

After a successful upload:
1. Add the pack to the available-face list.
2. Allow the user to select it.
3. Load only the current frame or required small data block when rendering.
4. Do not load the entire face library into RAM.
5. Keep the core firmware independent from uploaded face assets.

Do not stream every animation frame from the phone. Store the pack on the device and render it locally.

## 7. Main-loop ownership

Use the normal Arduino `setup()` and `loop()` flow. FreeRTOS is provided underneath by the ESP32 Arduino framework; custom application tasks are not needed for this first version.

Illustrative loop:

```cpp
void loop() {
    handleButtons();
    webServer.handleClient();
    updateApplication();
    updateFaceAnimation();
    updateBattery();

    if (displayDirty) {
        renderDisplay();
        displayDirty = false;
    }
}
```

Keep handlers short and avoid long blocking operations. Test upload behavior while checking button response and OLED refresh. If the synchronous server causes unacceptable input lag, evaluate an asynchronous server only after measuring the problem.

## 8. First proof of concept

Implement and test in this order:

1. Start the ESP32-C3 in AP mode with a protected password.
2. Serve one small HTML page from the device.
3. Connect a phone to the AP and open the local page.
4. Add one button on the page that sends a JSON POST request.
5. Receive and validate the request on the ESP32.
6. Update a text value in application state and mark the OLED dirty.
7. Confirm the main loop updates the OLED without direct drawing in the HTTP handler.
8. Add status reporting, STA fallback, LittleFS assets and face-pack upload in later steps.

## 9. Resource and reliability rules

- Keep JSON messages small.
- Bound upload size and process uploads in chunks.
- Avoid large temporary buffers and full-library RAM loading.
- Avoid continuous NVS writes; persist settings only when they change.
- Do not redraw the OLED when its content has not changed.
- Measure free heap, minimum-ever heap, largest free block, upload latency and button responsiveness on the actual board.
- Confirm the exact board flash size before choosing filesystem and future OTA partitions.
- USB firmware upload remains the initial firmware-update method. OTA is deferred.

## 10. Current implementation status

This is the agreed design and implementation plan, not a claim that the firmware or API has already been implemented or tested. GPIO assignments, exact board flash size, battery measurement circuit and final face-pack format remain subject to hardware verification.
