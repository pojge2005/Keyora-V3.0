# Keyora V3.0 Verification Plan

Record firmware build results separately from physical hardware results.

## Build checks

- [ ] PlatformIO environment resolves for the selected ESP32-C3 board.
- [ ] Clean firmware build succeeds.
- [ ] No new compiler warnings remain unexplained.
- [ ] Firmware starts and reports version/build information over serial.

## Hardware checks

- [ ] Board revision and GPIO map confirmed.
- [ ] OLED detected at the measured I2C address.
- [ ] OLED rendering and display-off/wake behavior verified.
- [ ] Four buttons debounce and report the correct events.
- [ ] RGB output verified, if fitted.
- [ ] Battery ADC path measured and calibrated.
- [ ] Charger/protection behavior checked against the exact module specification.
- [ ] Active and display-off current measured.

## Application checks

- [ ] Software clock rollover and elapsed-time behavior checked.
- [ ] Timer and stopwatch start, pause, resume, and reset checked.
- [ ] Alarm behavior checked against the software clock limitations.
- [ ] Settings survive reboot.
- [ ] Games handle input and exit correctly.

## Release record

For each test session record:
- Firmware commit
- Board revision
- Battery and display hardware details
- Test equipment
- Test steps and measured results
- Pass/fail and remaining issues

A successful compile does not prove hardware operation.
