# MeshCore for Arduino Nesso N1 - Web Flasher

Static browser installer for the community MeshCore port of the Arduino Nesso N1
(ESP32-C6 + SX1262).

## What it does

- Lists six firmware roles: Companion BLE, Companion USB, Repeater, Room Server,
  KISS Modem and Sensor.
- The user must choose a mode before the install buttons appear; none is preselected.
- **Update mode** writes only the application at `0x10000` and keeps
  settings, Wi-Fi credentials and BLE pairing. Leave **Erase device** unticked
  when asked. The update manifests must keep `new_install_prompt_erase: true`:
  with `false`, ESP Web Tools erases the whole flash before writing.
- **Full install** writes the merged image at `0x0` and erases NVS (settings and
  BLE bonds).
- Flashes through the browser Web Serial API using
  [esp-web-tools](https://github.com/esphome/esp-web-tools).
- No build step and no backend: it is a plain static site.

## Requirements

- Chrome or Edge on a desktop computer.
- A USB-C data cable.
- The page served over HTTPS (Cloudflare Pages provides it) or from
  `localhost`.

## Files

```text
index.html                            installer page, full/update choice
manifest-<role>.json                  full install, merged image at 0x0
manifest-<role>-update.json           update, app image at 0x10000
firmware/<env>-merged.bin             full install images
firmware/<env>-app.bin                update images
```

## Local test

```bash
cd webflasher
python3 -m http.server 8080
```

Open `http://localhost:8080` in Chrome or Edge. Web Serial works on
`localhost`.

## Deploy to Cloudflare Pages

```bash
wrangler pages deploy webflasher --project-name nesso-meshcore-flasher
```

No build command is required. The output directory is `webflasher`.

## Updating the firmware

1. Rebuild the images in the parent project:
   ```bash
   pio run -e Nesso_N1_companion_radio_ble
   pio run -e Nesso_N1_companion_radio_ble -t mergebin
   ```
2. Copy `firmware.bin` to `webflasher/firmware/<env>-app.bin` and
   `firmware-merged.bin` to `webflasher/firmware/<env>-merged.bin`.
3. Update the `version` field in the manifests.
4. Redeploy.

## Warning

Full install writes the bootloader, partition table and application at `0x0`
and erases NVS (settings and BLE bonds). Update mode writes only the
application at `0x10000` and keeps NVS. Back up the current flash first if
needed. The Nesso N1 requires `flash_mode = dio`; the images here are built
that way.

## Nota in italiano

Installer statico per il port community di MeshCore sull'Arduino Nesso N1
(ESP32-C6 + SX1262). Offre sei ruoli (Companion BLE, Companion USB, Repeater,
Room Server, KISS Modem, Sensor) e due modalita, da scegliere
esplicitamente: **aggiornamento**
scrive solo l'applicazione a `0x10000` e conserva impostazioni e accoppiamento
BLE; **installazione completa** scrive l'immagine merged a `0x0` e cancella la
NVS. Non richiede backend: si pubblica su Cloudflare Pages con
`wrangler pages deploy webflasher --project-name <nome>`. Fare un backup se
serve. Il Nesso N1 richiede `flash_mode = dio`.
