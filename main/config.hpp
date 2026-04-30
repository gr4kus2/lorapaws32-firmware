/**
 * @file config.hpp
 * @brief Persistent configuration via ESP-IDF NVS
 *
 * Stores tracker configuration in non-volatile storage (NVS):
 * - Device ID (32-bit identifier)
 * - Sleep intervals (moving vs stationary)
 * - LoRa TX power and spreading factor
 * - Device name (BLE advertising)
 * - Up to 4 geofence zones (circle only)
 *
 * Defaults applied on first boot or if NVS read fails.
 * Thread-safe: NVS uses its own mutex internally.
 *
 * @note Configuration is stored in NVS namespace "tracker_config" with
 *       individual keys for each setting (e.g., "device_id", "sleep_interval",
 *       "tx_power", "spreading_factor", "device_name", "zone_count", and
 *       dynamic keys like "zone0_lat", "zone0_lon", "zone0_rad", "zone0_name").
 *       On first boot or when NVS keys are missing, hardcoded defaults are used:
 *       - Device ID: 0x12345678 (must be unique per device)
 *       - Sleep interval: 300000ms (5 minutes when moving)
 *       - Stationary interval: 600000ms (10 minutes when not moving)
 *       - TX power: 22dBm (maximum allowed for SX1262)
 *       - Spreading factor: 7 (SF7 for fastest data rate)
 *       - Device name: "PetTracker" (for BLE advertising)
 *       - Geofence zones: One default "Home" zone at lat/lon 0, radius 100m
 *       Settings persist across reboots and deep sleep cycles. NVS handles
 *       wear leveling internally; no explicit erase needed for updates.
 */

#pragma once

#include "esp_err.h"
#include "geofence.hpp"
#include "nvs.h"
#include "nvs_flash.h"
#include <stdint.h>
#include <string.h>

constexpr size_t MAX_GEOFENCE_ZONES = 4;

struct TrackerConfig {
	uint32_t device_id;
	uint32_t sleep_interval_ms;
	uint32_t stationary_interval_ms;
	uint8_t tx_power;
	uint8_t spreading_factor;
	char device_name[32];
	CircleZone zones[MAX_GEOFENCE_ZONES];
	uint8_t zone_count;
};

class Config {
  public:
	static esp_err_t init ();

	static esp_err_t load (TrackerConfig& config);
	static esp_err_t save (const TrackerConfig& config);

	static esp_err_t get_device_id (uint32_t& device_id);
	static esp_err_t set_device_id (uint32_t device_id);

	static esp_err_t get_sleep_interval (uint32_t& interval_ms);
	static esp_err_t set_sleep_interval (uint32_t interval_ms);

	static esp_err_t get_stationary_interval (uint32_t& interval_ms);
	static esp_err_t set_stationary_interval (uint32_t interval_ms);

	static esp_err_t get_tx_power (uint8_t& tx_power);
	static esp_err_t set_tx_power (uint8_t tx_power);

	static esp_err_t get_spreading_factor (uint8_t& sf);
	static esp_err_t set_spreading_factor (uint8_t sf);

	/**
	 * @brief Get device name from NVS
	 * @param name Buffer to store device name
	 * @param max_len Maximum buffer size
	 * @return ESP_OK on success, error code otherwise
	 * @note If key not found in NVS, returns default name "PetTracker" and ESP_OK.
	 *       Callers who need to distinguish "stored value" vs "default" should use
	 *       nvs_get_str() directly.
	 */
	static esp_err_t get_device_name (char* name, size_t max_len);
	static esp_err_t set_device_name (const char* name);

  private:
	static esp_err_t get_u32 (nvs_handle_t handle, const char* key, uint32_t& value);
	static esp_err_t set_u32 (nvs_handle_t handle, const char* key, uint32_t value);
	static esp_err_t get_u8 (nvs_handle_t handle, const char* key, uint8_t& value);
	static esp_err_t set_u8 (nvs_handle_t handle, const char* key, uint8_t value);
	static esp_err_t get_str (nvs_handle_t handle, const char* key, char* value, size_t max_len);
	static esp_err_t set_str (nvs_handle_t handle, const char* key, const char* value);

	static constexpr char NVS_NS[] = "tracker_config";
	static constexpr uint32_t DEFAULT_DEVICE_ID = 0x12345678;
	static constexpr uint32_t DEFAULT_SLEEP_INTERVAL_MS = 300000;
	static constexpr uint32_t DEFAULT_STATIONARY_INTERVAL_MS = 600000;
	static constexpr uint8_t DEFAULT_TX_POWER = 22;
	static constexpr uint8_t DEFAULT_SPREADING_FACTOR = 7;
	static constexpr const char* DEFAULT_DEVICE_NAME = "PetTracker";
};
