# Add Arduino Nesso N1 (ESP32-C6 + SX1262) board variant

## Summary

Adds support for the **Arduino Nesso N1**, an ESP32-C6 board with an SX1262
radio, a 240x135 ST7789 display, PI4IOE5V6408 I2C GPIO expanders, a buzzer, a
BQ27220 fuel gauge and an AW32001E charger.

Base: `dev` (`24dd9dcc`, checked on 2026-12-24). The patch in this folder applies cleanly with
`git apply --check` on both `companion-v1.19.0` (`a2921870`) and `upstream/dev`.

## Files

- `boards/arduino_nesso_n1.json`
- `variants/arduino_nesso_n1/`:
  - `platformio.ini` (six environments)
  - `target.cpp` / `target.h`
  - `NessoN1Board.cpp` / `.h`
  - `NessoDisplay.cpp` / `.h`
  - `NessoExpander.cpp` / `.h`
- `examples/companion_radio/main.cpp`: optional `BLE_PIN_FIXED` support.
- `src/helpers/esp32/SerialBLEInterface.{cpp,h}`: BLE reliability changes.
- `docs/images/nesso-n1.svg`

## Environments

```text
Nesso_N1_companion_radio_ble
Nesso_N1_companion_radio_usb
Nesso_N1_repeater
Nesso_N1_room_server
Nesso_N1_kiss_modem
Nesso_N1_sensor
```

The names end with the suffixes used by `build.sh`, so the companion, repeater
and room-server release workflows build them without changes.

## Hardware notes

- **`flash_mode = dio` is required.** QIO images boot-loop on this board
  (verified on hardware).
- The I2C expander at `0x44` conflicts with the default SHT4x and INA226
  addresses, and the touch controller at `0x38` conflicts with AHTX0. Those
  drivers are disabled in the sensor environments.
- The onboard BMI270 IMU answers at `0x68`, the DS3231 address. The DS3231 probe
  is disabled (`DISABLE_DS3231_PROBE`); otherwise the clock is frozen and cannot
  be set (verified on hardware).
- Default radio settings: 910.525 MHz, BW 62.5 kHz, SF7, CR5, 22 dBm. Users
  must set a legal frequency for their country.

## BLE changes

`SerialBLEInterface` gets CCCD/authentication gating, a larger frame queue and a
shorter write interval. These are generic and can be split into a separate PR if
preferred.

## Testing

- All six environments build with PlatformIO (`pio run -e <env>`).
- Merged images build with `pio run -e <env> -t mergebin`.
- Flashed the companion BLE merged image at `0x0` on a physical Nesso N1.
- Verified BLE advertising (`MeshCore-<name>`) after boot.
- Set and read back the clock on the USB companion.
- Verified on the repeater that KEY1 turns the display back on.
- Room server, KISS modem and sensor are built but not tested on hardware.
- The hardware tests above used builds based on `companion-v1.19.0`.
- All six environments also build on `dev` (`24dd9dcc`) with this patch applied.
  The `dev` builds have not been tested on hardware yet.
- Known iOS quirk: the first pairing may show *"fail to restore nodes"*; closing
  and reopening the app, or forgetting the old pairing in iOS Bluetooth
  settings, resolves it.

## Checklist

- [ ] Rebase on `dev`
- [ ] CI builds at least `Nesso_N1_companion_radio_ble` and
      `Nesso_N1_repeater` (suggest adding them to `pr-build-check.yml`)
- [ ] Confirm whether the BLE changes should be a separate PR
- [ ] Confirm the default LoRa frequency/TX power for a community board
