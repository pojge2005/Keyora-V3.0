# Keyora V3.0 Hardware Requirements

## Confirmed baseline

| Item | Requirement | Status |
|---|---|---|
| MCU board | ESP32-C3 Super Mini | Selected; exact board revision to verify |
| Display | SSD1306 128x64 monochrome OLED | Selected |
| Display interface | I2C | Expected; verify module pinout |
| Input | Four tactile buttons | V2 carry-forward; verify assembly |
| Battery | Single-cell 3.7 V nominal Li-ion | V2 reference; confirm actual cell |
| Charging | Compatible single-cell Li-ion charger/protection | V2 used a TP4056-type module; verify exact module |
| RGB indicator | Optional RGB LED | V2 carry-forward; verify fitted hardware |
| Buzzer | Optional | Not confirmed |
| Key mechanism/actuator | Not specified | Requirements needed |

## Electrical requirements

- Confirm the exact ESP32-C3 Super Mini board revision and its schematic before assigning pins.
- Use 3.3 V-compatible logic for ESP32-C3 GPIO.
- Never apply battery voltage directly to a GPIO or the 3V3 rail.
- Confirm the board's supported power input path before connecting a battery.
- A Li-ion cell requires a charger suitable for a single-cell Li-ion battery and appropriate protection.
- A TP4056 charger board is not automatically a regulated 3.3 V supply. Confirm whether the selected module includes protection and how the load is connected.
- Add a battery voltage divider only after checking ADC range, resistor values, divider current, and the board's ADC characteristics.
- Calibrate battery voltage against a multimeter before displaying a percentage.
- Use current-limiting resistors for discrete LEDs. Use a suitable transistor/driver for loads that exceed GPIO capability.
- Check I2C pull-ups and ensure they do not pull the bus above 3.3 V.

## Display requirements

- SSD1306-compatible 128x64 panel.
- I2C address previously observed in V2: 0x3C. Scan the actual V3 assembly; do not assume this address.
- One firmware module owns display initialization and all display writes.
- Confirm the display module supply voltage and I2C pull-up voltage.

## Power behavior for initial V3

- Measure battery voltage through a verified sensing circuit.
- Show low-battery warning only after calibration and threshold selection.
- Blank or put the OLED into its supported low-power mode after inactivity.
- Wake the display on button input.
- Keep the ESP32 awake in the initial release; deep sleep is deferred.
- Measure actual current draw in active and display-off modes.

## Required bench checks

1. Identify board revision and pinout.
2. Confirm 3.3 V rail and power input path.
3. Scan I2C and confirm OLED address.
4. Verify all buttons and active polarity.
5. Verify RGB wiring and current limiting, if fitted.
6. Measure battery voltage at the cell and ADC input.
7. Verify charger status and protection using the exact module documentation.
8. Measure active and display-off current.

Do not connect an unverified battery, actuator, or external voltage source.
