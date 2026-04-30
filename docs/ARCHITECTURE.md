# LoRaPaws32 Firmware Architecture

## Overview

LoRaPaws32 is an ESP32-S3/C6-based pet tracker firmware that acquires GPS location and transmits it over LoRa (primary) or BLE (fallback). The device operates in a sleep/wake cycle to maximize battery life.

**Target Hardware:** ESP32-S3 (primary), ESP32-C6 (alternate)  
**GPS Module:** u-blox NEO-6M (NMEA, 115200 baud)  
**LoRa Transceiver:** SX1262 (915 MHz ISM band)  
**Accelerometer:** ST LIS3DH (I2C, wake-on-motion)  
**BLE:** GATT server with location/alert characteristics

---

## Boot Sequence

The `app_main()` function in `main.cpp` initializes drivers in dependency order:

| Order | Driver | Interface | Notes |
|-------|--------|-----------|-------|
| 1 | LED | GPIO | Status feedback, always init first |
| 2 | GPS | UART1 | Non-fatal if init fails |
| 3 | LoRa | SPI2 | **Fatal** if init fails |
| 4 | Accelerometer | I2C0 | Enables motion interrupt at 2g threshold |
| 5 | BLE | ESP-IDF stack | Starts advertising after init |
| 6 | Battery | ADC | Monitors via 100k/100k voltage divider |
| 7 | State Machine | - | Orchestrates all drivers |

After initialization, the main loop runs the state machine and resets the watchdog timer every second.

---

## State Machine

The `TrackerStateMachine` class (`state_machine.hpp/cpp`) implements the application logic:

```
┌─────┐   init()   ┌──────┐   timeout/button   ┌────────────────┐
│ INIT│──────────▶│ IDLE │───────────────────▶│ ACQUIRING_GPS  │
└─────┘            └──────┘                    └───────┬────────┘
                                                      │
                              ┌───────────────────────┘
                              │ GPS fix obtained
                              ▼
                     ┌────────────────┐   TX fails   ┌──────┐
                     │ TRANSMITTING    │─────────────▶│ERROR │
                     └───────┬────────┘               └──────┘
                             │ TX success or fallback
                             ▼
                     ┌──────────────┐   wake source   ┌──────┐
                     │ DEEP_SLEEP    │◀───────────────│ IDLE │
                     └──────────────┘                └──────┘
```

### States

| State | Description |
|-------|-------------|
| `INIT` | Initialization (transitional) |
| `IDLE` | Waiting for next transmission cycle |
| `ACQUIRING_GPS` | Reading GPS, waiting for fix (60s timeout) |
| `TRANSMITTING` | Sending via LoRa, falling back to BLE on failure |
| `DEEP_SLEEP` | Low-power mode, waiting for wake source |
| `ERROR` | TX failed after max retries (3) |

### Wake Sources

The device wakes from deep sleep via:

| Source | Trigger | Configuration |
|--------|---------|----------------|
| `TIMER` | Configurable interval (default 5 min moving, 10 min stationary) | `esp_sleep_enable_timer_wakeup()` |
| `BUTTON` | Button press (active-low, pulled high) | `esp_sleep_enable_gpio_wakeup()` |
| `MOTION` | LIS3DH interrupt on any axis > 2g | `esp_sleep_enable_ext1_wakeup()` |

### Data Flow

1. **GPS Acquisition**: UART1 receives NMEA sentences → `nmea_parser.hpp` parses GGA/RMC → `gps.hpp` stores location
2. **Geofence Check**: `geofence.hpp` checks if location is within defined zones using Haversine (circle) or ray casting (polygon)
3. **Transmission**: State machine calls `LoRaDriver::send()` → SX1262 transmits on 915 MHz → On failure, `BleServer::send_alert()` via GATT notification
4. **Sleep**: Device enters deep sleep, configured wake sources armed

---

## Hardware Interfaces

### SPI (LoRa SX1262)
- **Bus:** SPI2
- **Pins:** MOSI, MISO, SCK, NSS, RESET, BUSY, DIO1
- **Clock:** 1 MHz default
- **Notes:** DIO1 interrupt signals TX_DONE, RX_DONE, CAD events

### UART (GPS)
- **Port:** UART1
- **Baud:** 115200
- **Pins:** TX, RX, POWER (MOSFET control)
- **Protocol:** NMEA 0183 (GGA + RMC sentences)

### I2C (Accelerometer)
- **Bus:** I2C0
- **Address:** 0x19 (LIS3DH default)
- **Pins:** SDA, SCL, INT (motion interrupt)
- **Notes:** 400kHz, used for wake-on-motion detection

### ADC (Battery)
- **Channel:** ADC1_CHANNEL_0 (GPIO 10 on ESP32-S3)
- **Circuit:** 100k/100k voltage divider (1:2 ratio)
- **Range:** 0-4200mV → ADC readings
- **Full scale:** 4200mV = 100%, 3000mV = 0%

### BLE GATT Characteristics

| UUID | Name | Size | Access | Description |
|------|------|------|--------|-------------|
| 0x2A67 | Location | 17B | Read/Notify | Lat, Lon, Alt, Timestamp, Valid flag |
| 0x2A99 | Device Name | 31B | Read/Write | Configurable device identifier |
| 0x2A06 | Alert | 18B | Notify | Geofence breach notifications |

---

## Geofencing

The `geofence.hpp` module supports two zone types:

### CircleZone
- **Algorithm:** Haversine formula (great-circle distance)
- **Formula:** `a = sin²(Δφ/2) + cos(φ1)·cos(φ2)·sin²(Δλ/2)`
- **Coordinates:** Stored as int32_t × 1e6 (fixed-point)

### PolygonZone
- **Algorithm:** Ray casting (point-in-polygon)
- **Vertices:** Up to 16 points
- **Constraint:** Minimum 3 vertices required

---

## Configuration

Settings persist in ESP-IDF NVS (`config.hpp`):

| Key | Type | Default | Description |
|-----|------|---------|-------------|
| `device_id` | u32 | 0x12345678 | Unique device identifier |
| `sleep_interval` | u32 | 300000ms | Sleep duration when moving |
| `stationary_interval` | u32 | 600000ms | Sleep duration when stationary |
| `tx_power` | u8 | 22 dBm | LoRa transmission power |
| `spreading_factor` | u8 | 7 | LoRa SF7 (fastest) |
| `device_name` | string | "PetTracker" | BLE advertising name |
| `zoneN_*` | various | - | Geofence zone parameters |

---

## Build Configuration

Set target before building:
```bash
idf.py set-target esp32s3  # or esp32c6
idf.py build
```

Pin mappings in `board_config.h` automatically select correct GPIO based on target.

---

## Key Files

| File | Purpose |
|------|---------|
| `main.cpp` | Entry point, driver initialization |
| `state_machine.hpp/cpp` | Application logic, state transitions |
| `lora/sx1262.hpp/cpp` | SX1262 LoRa driver |
| `gps.hpp/cpp` | GPS UART driver |
| `nmea_parser.hpp` | NMEA sentence parsing (header-only) |
| `ble.hpp/cpp` | BLE GATT server |
| `geofence.hpp/cpp` | Boundary detection |
| `config.hpp/cpp` | NVS persistent configuration |
| `accelerometer.hpp/cpp` | LIS3DH I2C driver |
| `battery.hpp/cpp` | ADC battery monitoring |
| `board_config.h` | Pin assignments (ESP32-S3/C6) |
| `deep_sleep.hpp` | Wake source configuration |

---

## Testing

Host-based unit tests run without ESP-IDF hardware:
```bash
cd tests
mkdir -p build && cd build
cmake .. && make -j$(nproc)
./test_nmea_parser
./test_button_handler
./test_geofence
```

---

## Sleep Current Optimization

1. **GPS power MOSFET** - Disables GPS module in deep sleep
2. **LoRa sleep mode** - SX1262 enters low-power state
3. **I2C pullups disabled** - During deep sleep
4. **ADC disabled** - Battery monitoring only during active cycle
5. **BLE stopped** - Unless expecting connection