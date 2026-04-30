# LoRaPaws32 Firmware

**⚠️ IMPORTANT: Never merge PRs unless explicitly instructed by the user.**

ESP-IDF C++ firmware for the LoRaPaws32 pet tracker.

## Project Overview

- **Stack**: C++, ESP-IDF v6.0, FreeRTOS, LoRa SX1262, GPS, BLE
- **Targets**: ESP32-S3 (primary), ESP32-C6 (alternate)
- **Reference**: https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/

## Quick Reference

### Build Commands

```bash
# Activate ESP-IDF
. ~/.espressif/v6.0/esp-idf/export.sh

# Build
idf.py build

# Flash and monitor
idf.py -p /dev/ttyACM0 flash monitor
```

### Pin Configuration

See `main/board_config.h` for ESP32S3/ESP32C6 pin mappings.

### Testing

```bash
# Host-based unit tests
cd tests
mkdir -p build && cd build
cmake .. && make -j$(nproc)
./test_nmea_parser
./test_button_handler
./test_geofence
```

## Common Issues

- **sdkconfig target mismatch**: `rm -rf build sdkconfig` && rebuild
- **FreeRTOS API signatures**: Verify in ESP-IDF v6.0 headers
- **Port access**: Add user to `docker` group or use `sudo`

## Guides

See the `.agents/` folder for detailed guidelines:

- `.agents/guides/build.md` - Build commands and CI
- `.agents/guides/testing.md` - Unit testing
- `.agents/guides/git-auth.md` - SSH agent and git authentication
- `.agents/rules/git.md` - Git workflow
- `.agents/rules/github.md` - GitHub workflow
- `.agents/rules/workflow.md` - Agent workflow rules
- `.agents/rules/cpp.md` - **C++ Core Guidelines compliance**

## Contract Documents

| Document | Description |
|----------|-------------|
| [PROTOCOL.md](https://github.com/gdellis/LoRaPaws32/blob/main/docs/PROTOCOL.md) | LoRa packet binary format |
| [PINOUT.md](https://github.com/gdellis/LoRaPaws32/blob/main/docs/hardware/PINOUT.md) | Pin assignments |

## Sibling Repositories

| Repo | Description |
|------|-------------|
| [lorapaws32-hardware](https://github.com/gdellis/lorapaws32-hardware) | KiCad PCB designs |
| [lorapaws32-base-station](https://github.com/gdellis/lorapaws32-base-station) | Python Flask web app |
| [LoRaPaws32](https://github.com/gdellis/LoRaPaws32) | Meta-repo with docs & contracts |
