# Upstream proposal material

This folder contains draft material for proposing the Arduino Nesso N1 to the
MeshCore project. Nothing here has been submitted.

## Contents

- `ISSUE.md` - proposal to open on `meshcore-dev/MeshCore` before the PR.
- `PR.md` - description for the board/variant pull request.
- `nesso-n1-1.19.patch` - patch against `companion-v1.19.0` (`a2921870`).
- `flasher-config-entry.json` - `maker` and `device` entries to add to
  `meshcore-dev/flasher.meshcore.io/config.json`.
- `nesso_n1.svg` - image to copy to the flasher repository as `img/nesso_n1.svg`.

## Suggested order

1. Open `ISSUE.md` on `meshcore-dev/MeshCore` and wait for maintainer feedback.
2. Rebase the port on `dev`, then open the PR described in `PR.md`.
3. After the board is part of the MeshCore release builds, open a PR against
   `meshcore-dev/flasher.meshcore.io` with:
   - the `maker.arduino` entry,
   - the `device` entry from `flasher-config-entry.json`,
   - `img/nesso_n1.svg` copied from `docs/images/nesso-n1.svg`.

## Apply the patch on a clean tree

```bash
git clone https://github.com/meshcore-dev/MeshCore.git
cd MeshCore
git checkout dev
git apply /path/to/nesso-n1-1.19.patch
```

Build a target:

```bash
pio run -e Nesso_N1_companion_radio_ble
pio run -e Nesso_N1_companion_radio_ble -t mergebin
```

## Notes

- The board requires `flash_mode = dio`; QIO boot-loops.
- The environment names already match the `build.sh` suffixes.
- The BLE changes may need to be split into a separate PR.
