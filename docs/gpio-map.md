# Keyora V3.0 GPIO Map

## Status

No GPIO assignments are approved yet. The previous SmartKeychain V2.1/B3 pin map is reference material only and must not be copied without checking the exact ESP32-C3 Super Mini revision.

## Signals to allocate

| Function | Signal | V3 assignment |
|---|---|---|
| OLED | SDA | TBD |
| OLED | SCL | TBD |
| Button 1 | Previous | TBD |
| Button 2 | Next | TBD |
| Button 3 | Select | TBD |
| Button 4 | Back | TBD |
| Battery monitor | ADC input | TBD |
| RGB | Red | TBD / optional |
| RGB | Green | TBD / optional |
| RGB | Blue | TBD / optional |
| Buzzer | Output | TBD / optional |
| Charger status | Status input | TBD / only if available |

## Allocation rules

- Verify each GPIO against the exact board schematic and ESP32-C3 datasheet.
- Check boot-strapping, USB/JTAG, flash, and input-only or peripheral restrictions before assigning pins.
- Avoid strapping pins for externally driven signals unless the electrical behavior is understood and tested.
- Confirm ADC-capable pins and ADC attenuation/range before battery sensing.
- Confirm I2C pull-ups are compatible with 3.3 V logic.
- Record the final mapping here and in `include/config.h` only after bench verification.
