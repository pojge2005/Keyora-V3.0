# ESP32-C3 Capability and Resource Analysis — Keyora V3.0

**Purpose:** Evaluate the ESP32-C3 for local UI, face assets, Wi-Fi, local web serving, and future OTA updates.
**Target board:** ESP32-C3 Super Mini development board.
**Status:** Chip capabilities documented; exact board resources remain to be measured.

## 1. Important distinction: SoC vs development board

The ESP32-C3 is the silicon. The Super Mini is a third-party development board built around an ESP32-C3 module/chip. Board vendors and revisions may differ in:
- Flash capacity and module variant.
- Exposed GPIO pins and pin labels.
- USB-C implementation and USB-to-serial arrangement.
- Regulator, power input path, and current capability.
- Antenna layout and RF performance.

Do not assume the board has a specific flash size or that every chip GPIO is available on its headers. Read the module marking, inspect the board, and verify with a flash/board identification tool before fixing the memory map or pin map.

## 2. ESP32-C3 chip-level capabilities

The following are SoC-level capabilities from Espressif documentation. They are not a promise that all resources are exposed or usable on a particular Super Mini board.

| Resource | ESP32-C3 capability | Keyora relevance |
|---|---|---|
| CPU | Single-core 32-bit RISC-V, up to 160 MHz | UI, games, face rendering, HTTP processing |
| SRAM | 400 KB | Runtime data, stacks, Wi-Fi/network buffers, OLED buffer |
| ROM | 384 KB | Boot and ROM functions; not user file storage |
| RTC memory | 8 KB | Low-power retained data use cases |
| Wi-Fi | 2.4 GHz IEEE 802.11 b/g/n | Local AP and STA connectivity |
| Bluetooth | Bluetooth LE 5.0 | Available in silicon, excluded from current MVP |
| GPIO | Up to 22 on applicable variants | Buttons, I2C, ADC; board exposure and reserved pins vary |
| ADC | 12-bit SAR ADC | Battery voltage measurement after safe divider design/calibration |
| I2C | Controller support | SSD1306 OLED |
| SPI | Controller support | Potential external peripherals / flash interface |
| UART | Two controllers | Serial logging and peripherals |
| USB | USB Serial/JTAG controller | Supported programming/debug path depending on board |
| Security | Secure Boot, Flash Encryption, AES, SHA, RSA and related hardware | Potential future firmware integrity/security work |
| Timers | General-purpose and system timers | Non-blocking UI and animation scheduling |

**Memory clarification:** 400 KB SRAM is the total chip SRAM figure, not free application heap. Wi-Fi, networking, framework components, static data, task stacks, and buffers consume memory. Runtime free heap must be measured on the actual firmware build.

## 3. Flash capacity is board-dependent

The ESP32-C3 chip family has variants with different flash arrangements. The Super Mini board commonly uses an external-flash module, but the exact capacity must be read from the actual board/module. Do not commit a partition table based only on the board name.

Before deciding storage allocation:
1. Identify the module/chip marking.
2. Read detected flash size using the build/upload tooling.
3. Confirm the size in the PlatformIO build configuration and runtime where available.
4. Inspect the selected partition table.
5. Reserve space for the application, optional face assets, settings, and (if OTA is later implemented) a second application slot.

Flash is non-volatile storage; it is not RAM. Assets stored in flash should be read in small chunks or one frame at a time.

## 4. Keyora display and face-asset calculations

The SSD1306 is 128 × 64 monochrome.

Raw full-frame size:

128 × 64 ÷ 8 = 1,024 bytes = 1 KiB

| Raw bitmap content | Approximate raw size |
|---|---:|
| One full-screen frame | 1 KiB |
| 10 frames | 10 KiB |
| 25 frames | 25 KiB |
| 50 frames | 50 KiB |
| 100 frames | 100 KiB |

These figures exclude file headers, indexes, animation timing, filesystem overhead, and any compression metadata. Smaller sprites may use less storage.

Recommended approach:
- Keep a small default face set in firmware or a small default asset area.
- Store uploaded face packs in a filesystem partition, separate from the application image.
- Define a simple versioned asset format with dimensions, frame count, frame duration, and data length.
- Validate file type, dimensions, frame count, and maximum upload size.
- Load only the active frame into the display buffer.
- Do not allocate a full animation sequence in RAM.
- Reject an upload if free filesystem capacity is insufficient.
- Preserve a known-good default face if an uploaded asset is invalid.

The SSD1306 framebuffer is normally about 1 KiB for a full 128 × 64 monochrome frame. Additional application and library buffers may increase RAM use.

## 5. Local web server and data flow

The ESP32-C3 can host a local web interface over Wi-Fi. No cloud backend is required for the MVP.

Recommended data flow:

Phone browser → Wi-Fi AP or local Wi-Fi network → ESP32-C3 HTTP server → command/API handler → settings or face storage → OLED/UI

Recommended first implementation:
- Serve a small static web interface from the device filesystem.
- Use HTTP GET endpoints for device status and settings.
- Use HTTP POST for settings changes and face-pack uploads.
- Return compact JSON for status and command responses.
- Use a simple upload endpoint with strict size limits and validation.
- Keep physical buttons as the primary everyday control.
- Do not stream animation frames continuously from the phone; upload a face pack once, store it locally, and render it on the device.

Possible endpoint contract (names are illustrative, not implemented):
- GET /api/status — firmware version, connection mode, uptime, battery reading and free storage.
- GET /api/faces — list installed face packs.
- POST /api/faces/upload — upload a validated face pack.
- POST /api/faces/active — select an installed face.
- GET /api/settings — read settings.
- POST /api/settings — update supported settings.
- GET / — serve the web interface.

For the initial release, ordinary HTTP request/response is sufficient. WebSockets are optional and should be added only if live bidirectional updates are genuinely needed.

## 6. Wi-Fi operating policy

Agreed Keyora policy:
1. Attempt Station (STA) connection using saved credentials.
2. If STA connection fails within a defined timeout, start the Keyora Access Point (AP).
3. Start the local web server in the active mode.
4. Expose connection status on the OLED and web interface.
5. Provide a user-controlled way to retry or reconfigure Wi-Fi.

The first implementation does not require simultaneous AP+STA operation. The ESP32-C3 supports Wi-Fi station and soft-AP capabilities, but the agreed product behavior is sequential fallback to keep the connection policy simple.

Wi-Fi consumes significant power compared with an idle microcontroller. Do not keep the radio active continuously unless the user needs remote access. Define a deliberate connectivity policy after measuring current consumption.

## 7. RAM budget strategy

Do not divide the full 400 KB SRAM into fixed feature allocations before measuring the actual firmware. The Arduino framework and Wi-Fi stack consume a variable amount of memory.

Measure at runtime:
- Free heap.
- Minimum-ever free heap.
- Largest free heap block.
- Stack high-water marks if custom tasks are introduced.
- Memory before Wi-Fi start, after Wi-Fi start, after web server start, and during asset upload.

RAM rules:
- One OLED framebuffer where practical.
- One active face frame at a time.
- Bounded HTTP request and upload buffers.
- Stream uploaded files to flash in chunks instead of buffering the entire file.
- Avoid frequent dynamic String growth and repeated large allocations.
- Avoid unnecessary RTOS tasks and large task stacks.
- Keep game state small and local.

## 8. Flash partition planning

A final partition table cannot be selected until actual flash size and firmware size are known.

Potential partition roles:
- Bootloader and partition table.
- NVS for small settings and Wi-Fi credentials.
- Application slot A.
- Application slot B if OTA is implemented.
- Filesystem for uploaded face packs and web assets.
- Optional OTA metadata as required by the framework.

Important trade-off: dual application slots for OTA reduce the flash available for face assets and web files. If the actual board has only 4 MB flash, the firmware size and filesystem budget must be measured carefully before enabling OTA. Do not promise a particular face-pack capacity until the partition table is built and verified.

For the first prototype, USB firmware upload is sufficient. Keep OTA as a later milestone, but avoid hard-coding a storage layout that would make a future OTA design impossible.

## 9. Performance approach

Use one straightforward Arduino application loop for the MVP:
- Read buttons without blocking.
- Update UI and games using elapsed-time scheduling.
- Render only when the display changes or an animation frame is due.
- Process network requests in bounded operations.
- Avoid long delays and large synchronous file operations in the UI path.
- Keep the ESP32 framework's internal FreeRTOS usage; do not create custom tasks without a measured need.

Track:
- Boot time.
- Button response latency.
- Display frame/update timing.
- Free and minimum heap.
- Largest free heap block.
- Firmware image size.
- Filesystem usage.
- Wi-Fi connection time and reliability.
- Battery current with Wi-Fi off, AP active, and STA connected.

## 10. What the ESP32-C3 can and cannot reasonably do for Keyora

**Suitable for the MVP:**
- 128 × 64 monochrome UI and pixel-art faces.
- A few small games.
- Local Wi-Fi AP/STA connection.
- A lightweight local web server.
- Uploading and storing small face packs.
- Battery status reporting and settings.
- Future OTA, if flash capacity and partition layout permit.

**Keep out of the initial scope:**
- Large web frameworks or heavy web assets.
- Video, high-resolution graphics, or large animation buffers.
- Cloud backend and accounts.
- Continuous streaming of face frames from a phone.
- Large concurrent task architecture.
- Bluetooth features not required by the MVP.

## 11. Hardware verification checklist

- [ ] Read exact ESP32-C3 module/chip marking.
- [ ] Confirm detected flash size.
- [ ] Confirm Super Mini board revision and schematic/pinout.
- [ ] Identify exposed GPIO and avoid reserved/strapping/USB pins as applicable.
- [ ] Verify OLED I2C address and actual SDA/SCL wiring.
- [ ] Verify button wiring and pull-up arrangement.
- [ ] Confirm ADC-capable pin and battery measurement circuit before connecting a cell.
- [ ] Measure 3.3 V rail under Wi-Fi transmission load.
- [ ] Measure actual current in idle, display active, AP, and STA modes.

## 12. Development experiments

1. Build a minimal OLED + button firmware and record flash size and free heap.
2. Start Wi-Fi STA and record heap and current consumption.
3. Start AP fallback and test phone access.
4. Serve a minimal HTML page and compact JSON status endpoint.
5. Upload one small face asset and store it in flash.
6. Render the stored face without buffering the complete animation.
7. Stress-test repeated uploads, invalid files, and Wi-Fi reconnects.
8. Decide final filesystem and OTA partition sizes from measured results.

## 13. Official references

- ESP32-C3 Series Datasheet: https://documentation.espressif.com/esp32-c3_datasheet_en.pdf
- ESP32-C3 Technical Reference Manual: https://www.espressif.com/sites/default/files/documentation/esp32-c3_technical_reference_manual_en.pdf
- ESP-IDF ESP32-C3 documentation: https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/
- ESP-IDF partition tables: https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/api-guides/partition-tables.html
- ESP-IDF Wi-Fi documentation: https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/api-guides/wifi.html
- ESP-IDF OTA documentation: https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/api-reference/system/ota.html
- Arduino-ESP32 documentation: https://docs.espressif.com/projects/arduino-esp32/en/latest/

---

**Conclusion:** ESP32-C3 is suitable for the agreed Keyora V3.0 scope if firmware, web assets, and face packs are kept small and loaded deliberately. The final memory budget, upload limit, and OTA feasibility must be decided from the exact Super Mini flash capacity and measurements on the real prototype—not from chip-level maximums alone.
