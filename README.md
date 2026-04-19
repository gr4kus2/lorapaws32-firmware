# LoRaPaws32 Firmware

[![ESP-IDF](https://img.shields.io/badge/ESP--IDF-v6.0-green?logo=espressif)](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

ESP-IDF C++ firmware for the LoRaPaws32 pet tracker running on ESP32-S3 (primary) or ESP32-C6 (alternate).

## Features

- **GPS tracking** with NEO-6M module via UART
- **LoRa radio** (SX1262) for long-range communication to base station
- **BLE fallback** for direct phone connectivity
- **Motion detection** via LIS3DH accelerometer
- **Deep sleep** for maximum battery life
- **Watchdog timer** for fault detection

## Hardware

| Component | Part |
|-----------|------|
| MCU | ESP32-S3 or ESP32-C6 |
| LoRa | SX1262 (915 MHz) |
| GPS | u-blox NEO-6M |
| Accelerometer | LIS3DH |

See [PINOUT.md](https://github.com/gdellis/LoRaPaws32/blob/main/docs/hardware/PINOUT.md) for pin assignments.

## Building

### Prerequisites

- ESP-IDF v6.0
- Python 3.12+
- Docker (optional)

### Host Build

```bash
# Activate ESP-IDF
. ~/.espressif/v6.0/esp-idf/export.sh

# Set target
idf.py set-target esp32s3

# Build
idf.py build
```

### Docker Build

```bash
./build.sh
```

### Flash

```bash
idf.py -p /dev/ttyACM0 flash monitor
```

## Documentation

| Document | Description |
|----------|-------------|
| [PROTOCOL.md](https://github.com/gdellis/LoRaPaws32/blob/main/docs/PROTOCOL.md) | LoRa packet binary format |
| [PINOUT.md](https://github.com/gdellis/LoRaPaws32/blob/main/docs/hardware/PINOUT.md) | Pin assignments |

## Testing

### Host Tests

```bash
cd tests
mkdir -p build && cd build
cmake .. && make -j$(nproc)
./test_nmea_parser
./test_button_handler
./test_geofence
```

## Sibling Repositories

| Repo | Description |
|------|-------------|
| [lorapaws32-hardware](https://github.com/gdellis/lorapaws32-hardware) | KiCad PCB designs |
| [lorapaws32-base-station](https://github.com/gdellis/lorapaws32-base-station) | Python Flask web app |
| [LoRaPaws32](https://github.com/gdellis/LoRaPaws32) | Meta-repo with docs & contracts |

## License

MIT License - see [LICENSE](LICENSE)
