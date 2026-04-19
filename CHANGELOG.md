# LoRaPaws32 Firmware Changelog

## v0.2.0 (2026-04-19)

### Testing & CI/CD
- **Test coverage infrastructure**: Added host-based unit tests with Catch2, coverage reporting with lcov
- **Dynamic test discovery**: Coverage target now automatically discovers test targets
- **Git authentication guide**: Documentation for 1Password SSH agent setup

### Bug Fixes
- Fixed mock implementations (NVS flash, I2C, ADC, ESP sleep) for accurate test behavior
- Fixed self-referential handle pointer in ADC mock
- Use `esp_err_t` return types in ESP sleep mock for API consistency
- Fixed integer underflow in NVS string retrieval
- Multi-byte I2C reads now properly fill entire buffer

### Improvements
- Mock headers now use `static constexpr` and `enum` instead of macros for type safety
- Build system improvements for ESP-IDF v6.0 compatibility

---

## v0.1.0 (Earlier)

### Features
- Task watchdog timer in main loop
- NMEA checksum validation
- BLE struct packing with `#pragma pack`
- GPS buffer bounds checking
- Accelerometer support via i2c_master API
- Battery voltage reading

### Bug Fixes
- UART cleanup and GPIO error handling
- VLA replaced with `std::vector` in LoRa receive
- Error handling for component init calls
- LED toggle state management
