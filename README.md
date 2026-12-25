# MeshCore for Arduino Nesso N1

![Arduino Nesso N1](docs/images/nesso-n1.svg)

An unofficial community port of **[MeshCore](https://github.com/meshcore-dev/MeshCore) v1.19.0** to the **Arduino Nesso N1** (ESP32-C6 + SX1262).

This repository contains the board definition, the Nesso N1 hardware variant (display, I2C GPIO expander, buttons, buzzer, battery/charger), the PlatformIO environments, and prebuilt full-flash binaries.

> **Flash the firmware in your browser:** **[https://nesso-meshcore-flasher.pages.dev/](https://nesso-meshcore-flasher.pages.dev/)**
>
> No installation required. Use **Full install** for a first install or recovery, and **Update mode** to keep settings and BLE pairing.

> **Base version:** MeshCore `companion-v1.19.0` / `repeater-v1.19.0` / `room-server-v1.19.0`
> **Upstream commit:** `a2921870` (2026-12-03)
> **Port revision:** `v1.19.0-r2` (the device still reports `v1.19.0`, the MeshCore version)

---

## Status

The BLE companion, USB companion and repeater have been run on physical Arduino Nesso N1 hardware. The room server, KISS modem and sensor roles are built but have not been tested on hardware.

| Feature | Status |
| --- | --- |
| LoRa radio (SX1262) RX / TX | Tested |
| ST7789 240x135 display | Tested |
| KEY1 button | Tested on companion and repeater; room server and sensor only built |
| KEY2 button | Initialised, no MeshCore action |
| Clock (set and read back) | Tested on USB companion and repeater (`v1.19.0-r2`) |
| Buzzer | Tested |
| Battery gauge (BQ27220) | Tested |
| Charger (AW32001E) | Tested |
| USB CDC companion | Tested |
| BLE companion | Tested (see the iOS note below) |
| Wi-Fi companion | Tested |
| External I2C sensors (Grove / Qwiic) | Tested |
| Touchscreen input | Not used by MeshCore (button-driven UI) |
| Onboard BMI270 IMU | Not exposed by the MeshCore sensor framework |

### iOS first-pairing note

On iOS the **first** BLE pairing can show a red *"cannot retrieve device info"* or timeout error, or a *"fail to restore nodes"* error, and stay on the *"connecting"* screen even though the device is actually connected. This is a known MeshCore/iOS quirk; Android is not affected.

**Workaround:** close and reopen the app, or in iOS Bluetooth settings choose **Forget This Device** for the Nesso N1 (an old pairing must be removed before re-pairing) and connect again. The second connection works. The guided first-setup screen may not start after reconnecting; in that case configure the device manually.

The firmware includes an authentication + CCCD notification gating mitigation, but the forget/reconnect workaround is still the reliable fix if you hit the issue.

The Nesso companion BLE advertises a stable random static address derived from the factory MAC (the name is `MeshCore-` followed by the node name) instead of the public address. This stops phones from retrying a stale bond after the device NVS has been erased. After a full flash, forget the old `MeshCore-<name>` entry in the phone Bluetooth settings and in the app before pairing again; app-only updates keep the bond.

### Changes in v1.19.0-r2

- **Clock fixed (all roles).** In v1.19.0 the onboard BMI270 IMU was mistaken for a DS3231 clock. The device time was frozen at a wrong date and could not be set. Updating is recommended for everyone.
- **KEY1 enabled on repeater, room server and sensor.** In v1.19.0 the button code was not compiled into these roles, so the display could not be turned back on after its 20-second timeout.
- Local build paths are no longer embedded in the binaries.

---

## Hardware

The Arduino Nesso N1 is a compact ESP32-C6 board made by Arduino with M5Stack.

| Component | Details |
| --- | --- |
| MCU | ESP32-C6, 16 MB flash, 320 KB RAM |
| Radio | SX1262 LoRa transceiver |
| Display | ST7789, 240x135, 1.14" (touch controller not used) |
| I2C | SDA = GPIO10, SCL = GPIO8 |
| GPIO expander | PI4IOE5V6408 at `0x43` (E0) and `0x44` (E1) |
| Battery gauge | BQ27220 at `0x55` |
| Charger | AW32001E at `0x49` |
| Buzzer | GPIO11 |
| Buttons | KEY1 / KEY2 via the expander at `0x43` |
| Grove / Qwiic / HAT | Grove power enable via the expander at `0x44` |
| USB | USB-C, native USB CDC |

### LoRa defaults

| Setting | Value |
| --- | --- |
| Frequency | 910.525 MHz |
| Bandwidth | 62.5 kHz |
| Spreading factor | SF7 |
| Coding rate | 5 |
| TX power | 22 dBm |

> Set the frequency and TX power allowed in your country before transmitting. These defaults can be changed from the MeshCore client or by editing `variants/arduino_nesso_n1/platformio.ini`.

### Pinout used by the port

```
LoRa SX1262:  SCK=20  MISO=22  MOSI=21  NSS=23  DIO1=15  BUSY=19  RESET=NC
LCD:          CS=17   DC=16    backlight/reset via expander
I2C:          SDA=10  SCL=8
Buzzer:       GPIO11
```

---

## Firmware variants

| PlatformIO environment | Role | Interfaces | Full-flash binary |
| --- | --- | --- | --- |
| `Nesso_N1_companion_radio_ble` | Companion (recommended for the mobile app) | BLE + Wi-Fi | [`firmware/Nesso_N1_companion_radio_ble/firmware-merged.bin`](firmware/Nesso_N1_companion_radio_ble/firmware-merged.bin) |
| `Nesso_N1_companion_radio_usb` | Companion over USB | USB CDC | [`firmware/Nesso_N1_companion_radio_usb/firmware-merged.bin`](firmware/Nesso_N1_companion_radio_usb/firmware-merged.bin) |
| `Nesso_N1_repeater` | Repeater | LoRa | [`firmware/Nesso_N1_repeater/firmware-merged.bin`](firmware/Nesso_N1_repeater/firmware-merged.bin) |
| `Nesso_N1_room_server` | Room server | LoRa | [`firmware/Nesso_N1_room_server/firmware-merged.bin`](firmware/Nesso_N1_room_server/firmware-merged.bin) |
| `Nesso_N1_kiss_modem` | KISS modem | USB CDC | [`firmware/Nesso_N1_kiss_modem/firmware-merged.bin`](firmware/Nesso_N1_kiss_modem/firmware-merged.bin) |
| `Nesso_N1_sensor` | Sensor node | LoRa | [`firmware/Nesso_N1_sensor/firmware-merged.bin`](firmware/Nesso_N1_sensor/firmware-merged.bin) |

The same binaries are also attached to the **[v1.19.0-r2 release](https://github.com/chinderdelis/meshcore-arduino-nesso-n1/releases/tag/v1.19.0-r2)** as `<env>-app.bin` (application-only, `0x10000`) and `<env>-merged.bin` (full flash, `0x0`).

Each `firmware/<env>/` directory contains:

- `firmware-merged.bin` — complete flash image, flash at `0x0` (first install or recovery; works from stock/Meshtastic, but erases NVS).
- `firmware.bin` — application-only image, flash at `0x10000` (recommended for updates; keeps settings and BLE pairing).

### Default credentials

| Firmware | Credential | Default |
| --- | --- | --- |
| BLE companion | BLE PIN | `123456` (fixed) |
| Repeater | Admin password | `password` |
| Room server | Admin password | `password` |
| Room server | Room password | `hello` |

> Change the default admin/room passwords before deploying a repeater or room server.

---

## Flashing

You need Python and [esptool](https://github.com/espressif/esptool). The Nesso N1 uses the ESP32-C6.

### Browser installer (recommended)

**Open the web flasher: [https://nesso-meshcore-flasher.pages.dev/](https://nesso-meshcore-flasher.pages.dev/)**

The self-contained static web flasher exposes the six roles and uses esp-web-tools. It needs no backend. The source is in [`webflasher/`](webflasher/), with details in [`webflasher/README.md`](webflasher/README.md).

### 1. Full flash (first install or recovery)

Use this when the board is running stock firmware, Meshtastic, or any other firmware, or to recover a board. The merged image also contains a blank NVS region, so this erases settings and BLE bonds; you must pair the device again afterwards. Forget the old `MeshCore-<name>` entry on the phone before re-pairing.

```bash
esptool.py --chip esp32c6 --port /dev/ttyACM0 --baud 460800 \
  write_flash 0x0 firmware-merged.bin
```

On esptool v5 the command is the same, but the executable is usually `esptool`:

```bash
esptool --chip esp32c6 --port /dev/ttyACM0 --baud 460800 \
  write_flash 0x0 firmware-merged.bin
```

### 2. Application-only update (recommended for upgrades)

Use this when MeshCore is already installed. It writes only the application and keeps NVS, so Wi-Fi/radio settings and the BLE pairing survive:

```bash
esptool.py --chip esp32c6 --port /dev/ttyACM0 --baud 460800 \
  write_flash 0x10000 firmware.bin
```

The web flasher's **Update mode** uses this same offset. Keeping the BLE bond also avoids the iOS first-pairing timeout on every update.

> **Web flasher:** [https://nesso-meshcore-flasher.pages.dev/](https://nesso-meshcore-flasher.pages.dev/) — choose **Full install** for a first install or recovery, and **Update mode** for app-only updates that keep settings and the BLE bond.

### Serial port / download mode quirk

The ESP32-C6 on the Nesso N1 can remain in download mode (`boot:0x4`) and the `/dev/ttyACM0` port may not appear. If flashing fails:

1. Unplug the USB-C cable.
2. Plug it back in **without holding any button**.
3. Retry the flash command.

If the board is still stuck in download mode, reset it with:

```bash
esptool --port /dev/ttyACM0 --after hard_reset chip_id
```

or:

```bash
esptool --port /dev/ttyACM0 run
```

On Linux, make sure your user is in the `dialout` group.

### Keep a backup

Before flashing, make a full 16 MB backup of the original firmware:

```bash
esptool --port /dev/ttyACM0 read_flash 0x0 0x1000000 nesso_full_16MB.bin
```

The backup may contain Wi-Fi credentials and radio keys. **Do not commit it to a public repository.** This repository's `.gitignore` excludes the local `backup/` directory for that reason.

---

## Building from source

### Requirements

- [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/) (`pio`)
- The `pioarduino` ESP32 platform used by this port: `53.03.13-1`
- The RISC-V toolchain pinned below

If the RISC-V toolchain fails to install or link, pin it manually:

```bash
pio pkg install -g -t "toolchain-riscv32-esp@13.2.0+20240530" --force
```

### Build an environment

```bash
pio run -e Nesso_N1_companion_radio_ble
```

Available environments:

```text
Nesso_N1_companion_radio_ble
Nesso_N1_companion_radio_usb
Nesso_N1_repeater
Nesso_N1_room_server
Nesso_N1_kiss_modem
Nesso_N1_sensor
```

### Build the full-flash image

```bash
pio run -e Nesso_N1_companion_radio_ble -t mergebin
```

The merged image is written to:

```text
.pio/build/Nesso_N1_companion_radio_ble/firmware-merged.bin
```

The prebuilt binaries in `firmware/` were produced this way.

> The board definition sets `flash_mode = dio`. The Nesso N1 boot-loops with QIO images, so do not override this to QIO.

### Upload directly

```bash
pio run -e Nesso_N1_companion_radio_ble -t upload
```

---

## Sensors and I2C conflicts

The Nesso N1 uses the I2C bus for several onboard devices, and some addresses collide with common sensor defaults. The port disables the conflicting sensor drivers in all sensor-enabled environments:

| Driver | Default address | Conflict | Resolution |
| --- | --- | --- | --- |
| SHT4x | `0x44` | GPIO expander E1 at `0x44` | Disabled (`-UENV_INCLUDE_SHT4X`) |
| INA226 | `0x44` | GPIO expander E1 at `0x44` | Disabled (`-UENV_INCLUDE_INA226`) |
| AHTX0 | `0x38` | Touch controller at `0x38` | Disabled (`-UENV_INCLUDE_AHTX0`) |
| DS3231 clock | `0x68` | BMI270 IMU at `0x68` | Probe disabled (`-D DISABLE_DS3231_PROBE`, all environments) |

The remaining external sensor drivers are enabled: BME280, BMP280, SHTC3, LPS22HB, INA3221, INA219, INA260, MLX90614, VL53L0X, BME680, and BMP085. GPS is disabled (`ENV_INCLUDE_GPS=0`).

> The onboard BMI270 IMU is not part of MeshCore's environment sensor framework. Because it shares address `0x68` with the DS3231, an external DS3231 clock module cannot be used on this bus.

---

## Buttons, display, and power

- **KEY1** is the MeshCore user button (short/long press, multi-click).
- **KEY2** is initialised but not assigned a MeshCore action.
- The display is driven by LovyanGFX (`ST7789`, 240x135). Backlight and reset are controlled through the I2C expander.
- The touchscreen controller is not used; the MeshCore UI is button-driven.
- Battery voltage is read from the BQ27220 fuel gauge; the AW32001E charger is configured at boot.
- `powerOff()` puts the board into its lowest-power off state through the expander.

---

## Repository layout

```text
boards/arduino_nesso_n1.json          Board definition for PlatformIO
variants/arduino_nesso_n1/
  platformio.ini                      Nesso N1 environments
  target.cpp / target.h               Radio, RTC, sensor and display wiring
  NessoN1Board.cpp / .h               Board init, charger, battery, power
  NessoDisplay.cpp / .h               ST7789 display via LovyanGFX
  NessoExpander.cpp / .h              PI4IOE5V6408 expander and buttons
firmware/<env>/                       Prebuilt application and merged images
docs/images/nesso-n1.svg              Nesso N1 image (courtesy of Arduino)
```

The rest of the tree is the upstream MeshCore source at `v1.19.0`.

### Changes from upstream

- Added `boards/arduino_nesso_n1.json` and the `variants/arduino_nesso_n1/` hardware variant.
- Added six PlatformIO environments (BLE companion, USB companion, repeater, room server, KISS modem, sensor).
- Added `BLE_PIN_FIXED` support in `examples/companion_radio/main.cpp` so the BLE PIN stays at `123456`.
- BLE improvements in `SerialBLEInterface`:
  - `PROPERTY_WRITE_NR` on the RX characteristic.
  - Notification (CCCD) and authentication gating so responses are queued until the client is ready.
  - Frame queue increased from 4 to 8.
  - Minimum write interval reduced from 60 ms to 30 ms.
  - Advertising restart delay after an authentication failure reduced to 1 s.
  - Optional `BLE_ERASE_BONDS_ON_BOOT` macro (disabled by default).
- Disabled SHT4x, INA226, and AHTX0 in the sensor environments to avoid I2C address conflicts.
- Disabled the DS3231 clock probe, which mistook the onboard BMI270 IMU for a clock.
- Mapped local build paths out of the binaries (`-ffile-prefix-map`).
- Added prebuilt application and full-flash binaries under `firmware/`.
- Removed the upstream GitHub Actions workflows, which target upstream boards and would not build this port.

---

## Credits

- **MeshCore** by Scott Powell / [rippleradios.com](https://rippleradios.com) and contributors — MIT License.
- **Arduino Nesso N1** hardware by [Arduino](https://www.arduino.cc) / M5Stack.
- **LovyanGFX**, **RadioLib**, and the upstream MeshCore dependencies.
- Nesso N1 port by [Antonino Albanese (chinderdelis)](https://github.com/chinderdelis).

This is an unofficial community port. It is not affiliated with or endorsed by Arduino or the MeshCore project.

---

## License

This project follows the upstream MeshCore license: **MIT**. See [`license.txt`](license.txt).

LoRa regulations vary by country. You are responsible for using a legal frequency, bandwidth, and transmit power.

---

## Italiano (breve)

Port non ufficiale di MeshCore v1.19.0 per Arduino Nesso N1. **Flasher web:** [https://nesso-meshcore-flasher.pages.dev/](https://nesso-meshcore-flasher.pages.dev/). Usa **Full install** per la prima installazione o il ripristino; **Update mode** per aggiornare mantenendo impostazioni e pairing BLE. Dopo un full flash, dimentica il vecchio `MeshCore-<nome>` dal telefono e riassocialo. Il PIN BLE è `123456`. La frequenza predefinita è 910.525 MHz: verifica che sia legale nel tuo paese.
