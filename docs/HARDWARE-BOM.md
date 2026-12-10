# Keyora V3.0 — Hardware Component List

**Status:** Draft bill of materials (BOM)  
**Purpose:** Consolidated hardware inventory and procurement checklist  
**Target controller:** ESP32-C3 Super Mini  
**Display:** SSD1306 128x64 OLED

This file is a separate hardware list. It does not replace or modify existing project documentation. Quantities are initial estimates; confirm actual modules, board revision, wiring, and electrical ratings before assembly or purchase.

## 1. Core components

| Component | Quantity | Purpose | Status |
|---|---:|---|---|
| ESP32-C3 Super Mini | 1 | Main controller and Wi-Fi AP/STA | Required |
| SSD1306 128x64 OLED | 1 | Home screen, UI, faces, and games | Required |
| Momentary push buttons | 4 | Previous, Next, Select, Back | Required |
| 3.7V single-cell Li-ion battery (1S) | 1 | Portable power source | Required; cell details to verify |
| USB cable suitable for the board | 1 | Programming and supported power input | Required |
| Prototype PCB / perfboard | 1 | Circuit assembly | As needed |
| Jumper / hookup wires | As needed | Electrical connections | Required |

## 2. Power and battery components

| Component | Quantity | Purpose | Status |
|---|---:|---|---|
| TP4056-based charger module | 1 | 1S Li-ion charging | Required only after exact module is verified |
| Battery protection circuit | 1, if not integrated | Over-charge / over-discharge / over-current protection | Required unless already provided by battery/module |
| Regulated power path suitable for ESP32 board | 1, if required | Supply stable voltage to the board | Depends on verified board and power-path design |
| 100kΩ resistors | 2 | Candidate battery voltage divider | Conditional; values must be calculated and verified |
| 10µF capacitors | 1–2 | Local supply decoupling / stabilization | Recommended |
| 100nF ceramic capacitors | 2–3 | High-frequency supply decoupling | Recommended |
| 470µF capacitor | 1 | Optional bulk filtering if measurements justify it | Optional |

**Power safety:** Do not connect a Li-ion cell directly to the ESP32 3V3 pin. Confirm the Super Mini board's input and regulator path, charger-module variant, battery protection, and load wiring before connecting power. A TP4056 charger is not automatically a regulated 3.3V supply or a complete power-path solution.

## 3. Resistors and signal components

| Component | Quantity | Purpose | Status |
|---|---:|---|---|
| 10kΩ resistors | 2–4 | Optional external button pull-ups / signal conditioning | Optional; internal pull-ups may be sufficient |
| 220Ω–330Ω resistors | 1–2 | RGB LED current limiting, if RGB LED is fitted | Conditional |
| 110Ω resistors | Existing stock; quantity to verify | Possible LED circuit use only after current calculation | Not assigned |

The battery divider must be designed for the actual maximum battery voltage and ESP32-C3 ADC limits. Do not assume a divider value is safe without checking the circuit and measuring it.

## 4. Optional components — not required for MVP

| Component | Quantity | Purpose | Decision |
|---|---:|---|---|
| RGB LED | 1 | Optional status indication | Optional |
| Buzzer | 1 | Optional sound feedback | Optional |
| RTC module | 1 | Persistent wall-clock time | Deferred; software clock first |

## 5. Not required for Keyora V3.0 MVP

Do not add these sensors to the initial build:

- PIR motion sensor
- DHT11 temperature / humidity sensor
- MQ gas sensor
- Ultrasonic distance sensor
- GPS module
- INMP441 microphone
- LDR light sensor

They do not support the agreed MVP requirements.

## 6. Required verification before assembly

- [ ] Confirm exact ESP32-C3 Super Mini board revision and pinout.
- [ ] Confirm OLED supply voltage, I2C address, SDA/SCL wiring, and pull-up voltage.
- [ ] Confirm four-button wiring and safe GPIO choices.
- [ ] Confirm battery chemistry, cell count, capacity, and protection.
- [ ] Confirm whether the TP4056 module includes protection and identify its exact variant.
- [ ] Confirm battery-to-board power path and regulator requirements.
- [ ] Design and verify the battery voltage divider before connecting it to an ADC pin.
- [ ] Check capacitor voltage ratings and polarity where applicable.
- [ ] Measure supply rails before connecting the ESP32 and OLED.

## 7. Battery configuration decision

The current BOM assumes a **single-cell 3.7V nominal (1S) Li-ion battery** as the intended baseline, based on the earlier project inventory. This is not yet confirmed for the physical V3.0 unit.

If using a 7.4V nominal (2S) battery pack, do not use the 1S TP4056 charging arrangement. The charger, protection, regulator, and voltage-monitoring design must be selected for a 2S pack.

---

**Procurement rule:** Reuse verified components already in inventory. Do not purchase optional sensors or modules. Finalize quantities and electrical specifications only after inspecting the actual hardware.
