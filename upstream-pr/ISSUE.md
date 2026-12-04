# [Feature request] Add Arduino Nesso N1 (ESP32-C6 + SX1262) support and flasher entry

## Summary

I would like to propose adding the **Arduino Nesso N1** to MeshCore and to the
official web flasher at `flasher.meshcore.io`.

The Nesso N1 is an Arduino/M5Stack board based on the **ESP32-C6** with an
**SX1262** LoRa transceiver, a 240x135 ST7789 display, two buttons through a
PI4IOE5V6408 I2C expander, a buzzer, a BQ27220 fuel gauge and an AW32001E
charger.

## Existing community port

I maintain an unofficial port that is already built and tested on hardware:

- Repository: https://github.com/chinderdelis/meshcore-arduino-nesso-n1
- Base: MeshCore `companion-v1.19.0` (upstream commit `a2921870`)
- Environments:
  - `Nesso_N1_companion_radio_ble`
  - `Nesso_N1_companion_radio_usb`
  - `Nesso_N1_repeater`
  - `Nesso_N1_room_server`
  - `Nesso_N1_kiss_modem`
  - `Nesso_N1_sensor`

The port adds:

- `boards/arduino_nesso_n1.json`
- `variants/arduino_nesso_n1/` with the display, expander, board power/battery
  and radio wiring.
- A fixed BLE PIN option (`BLE_PIN_FIXED`) used by the companion build.
- BLE reliability changes in `SerialBLEInterface` (CCCD/authentication gating,
  larger frame queue, shorter write interval).

Hardware tested: LoRa RX/TX, display, buttons, buzzer, battery gauge, charger,
USB CDC companion, BLE companion, Wi-Fi companion, external I2C sensors.

## Important hardware note

The Nesso N1 must be built with **`flash_mode = dio`**. Images built with QIO
boot-loop on this board (confirmed on hardware). The board definition in the
port already sets DIO.

## Request

1. Would you accept a PR against `dev` adding the board definition and variant
   (plus the generic BLE changes, either in the same PR or split into two)?
2. Would you accept a follow-up PR to `meshcore-dev/flasher.meshcore.io` adding
   an `Arduino` maker and an `Arduino Nesso N1` device entry once the board is
   part of the MeshCore release builds?

The environment names already end with the suffixes used by `build.sh`
(`_companion_radio_ble`, `_companion_radio_usb`, `_repeater`, `_room_server`),
so the existing release workflows should pick them up without changes.

I can provide the patch, build logs and a hardware test report.
