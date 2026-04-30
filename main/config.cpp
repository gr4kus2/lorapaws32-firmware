#include "config.hpp"
#include "esp_log.h"

static const char* TAG = "config";

// Creates a default "Home" zone centered at 0,0 with 100m radius.
// Used when no zones are configured in NVS (first boot scenario).
static void
set_default_zones (TrackerConfig& config) {
	config.zone_count = 1;
	zone_set_name (config.zones[0], "Home");
	config.zones[0].center.latitude = 0;
	config.zones[0].center.longitude = 0;
	config.zones[0].radius_m = 100;
}

esp_err_t
Config::init () {
	// Attempt NVS initialization. If partition layout changed or no free pages,
	// erase and reinitialize. This handles firmware updates that change NVS layout.
	esp_err_t ret = nvs_flash_init ();
	if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
		ESP_LOGW (TAG, "NVS partition was truncated, erasing and reinitializing");
		ret = nvs_flash_erase ();
		if (ret != ESP_OK) {
			ESP_LOGE (TAG, "Failed to erase NVS: %s", esp_err_to_name (ret));
			return ret;
		}
		ret = nvs_flash_init ();
	}
	return ret;
}

esp_err_t
Config::load (TrackerConfig& config) {
	nvs_handle_t handle;
	// NVS key naming convention: lowercase with underscores for single values,
	// "zone{N}_lat/lon/rad/name" pattern for geofence zone components.
	esp_err_t ret = nvs_open (NVS_NS, NVS_READONLY, &handle);
	if (ret != ESP_OK) {
		ESP_LOGE (TAG, "Failed to open NVS namespace: %s", esp_err_to_name (ret));
		return ret;
	}

	// Track if any value was successfully read from NVS. If all reads fail,
	// likely first boot or NVS corrupted. Defaults applied for each missing key.
	bool any_read_ok = false;

	ret = get_u32 (handle, "device_id", config.device_id);
	if (ret == ESP_OK) {
		any_read_ok = true;
	} else {
		config.device_id = DEFAULT_DEVICE_ID;
	}

	ret = get_u32 (handle, "sleep_interval", config.sleep_interval_ms);
	if (ret == ESP_OK) {
		any_read_ok = true;
	} else {
		config.sleep_interval_ms = DEFAULT_SLEEP_INTERVAL_MS;
	}

	ret = get_u32 (handle, "stationary_interval", config.stationary_interval_ms);
	if (ret == ESP_OK) {
		any_read_ok = true;
	} else {
		config.stationary_interval_ms = DEFAULT_STATIONARY_INTERVAL_MS;
	}

	ret = get_u8 (handle, "tx_power", config.tx_power);
	if (ret == ESP_OK) {
		any_read_ok = true;
	} else {
		config.tx_power = DEFAULT_TX_POWER;
	}

	ret = get_u8 (handle, "spreading_factor", config.spreading_factor);
	if (ret == ESP_OK) {
		any_read_ok = true;
	} else {
		config.spreading_factor = DEFAULT_SPREADING_FACTOR;
	}

	ret = get_str (handle, "device_name", config.device_name, sizeof (config.device_name));
	if (ret == ESP_OK) {
		any_read_ok = true;
	} else {
		strlcpy (config.device_name, DEFAULT_DEVICE_NAME, sizeof (config.device_name));
	}

	ret = get_u8 (handle, "zone_count", config.zone_count);
	if (ret == ESP_OK) {
		any_read_ok = true;
	} else {
		config.zone_count = 0;
	}

	// Load geofence zones from NVS. Each zone has 4 keys: lat, lon, radius, name.
	// Zone count determines how many to attempt reading; silently skip missing zone data.
	for (uint8_t i = 0; i < config.zone_count && i < MAX_GEOFENCE_ZONES; i++) {
		char key[16];
		snprintf (key, sizeof (key), "zone%d_lat", i);
		ret = get_u32 (handle, key, (uint32_t&)config.zones[i].center.latitude);
		if (ret == ESP_OK) {
			any_read_ok = true;
		}

		snprintf (key, sizeof (key), "zone%d_lon", i);
		ret = get_u32 (handle, key, (uint32_t&)config.zones[i].center.longitude);
		if (ret == ESP_OK) {
			any_read_ok = true;
		}

		snprintf (key, sizeof (key), "zone%d_rad", i);
		ret = get_u32 (handle, key, config.zones[i].radius_m);
		if (ret == ESP_OK) {
			any_read_ok = true;
		}

		snprintf (key, sizeof (key), "zone%d_name", i);
		get_str (handle, key, config.zones[i].name, sizeof (config.zones[i].name));
	}

	// If no zones configured, apply default "Home" zone. Ensures at least
	// one zone exists for geofence logic to reference.
	if (config.zone_count == 0) {
		set_default_zones (config);
	}

	nvs_close (handle);
	if (any_read_ok) {
		ESP_LOGI (
			TAG, "Config loaded: device_id=0x%08x, sleep=%ums, stationary=%ums, tx_power=%u, sf=%u",
			config.device_id, config.sleep_interval_ms, config.stationary_interval_ms,
			config.tx_power, config.spreading_factor);
	} else {
		ESP_LOGW (TAG,
				  "Config load failed, using defaults: device_id=0x%08x, sleep=%ums, "
				  "stationary=%ums, tx_power=%u, sf=%u",
				  config.device_id, config.sleep_interval_ms, config.stationary_interval_ms,
				  config.tx_power, config.spreading_factor);
	}
	return any_read_ok ? ESP_OK : ESP_ERR_NOT_FOUND;
}

esp_err_t
Config::save (const TrackerConfig& config) {
	nvs_handle_t handle;
	esp_err_t ret = nvs_open (NVS_NS, NVS_READWRITE, &handle);
	if (ret != ESP_OK) {
		ESP_LOGE (TAG, "Failed to open NVS namespace: %s", esp_err_to_name (ret));
		return ret;
	}

	// Write all config values to NVS. Any failure aborts the entire save operation.
	// NVS handles wear leveling automatically; writes go to free pages.
	ret = set_u32 (handle, "device_id", config.device_id);
	if (ret != ESP_OK) {
		goto cleanup;
	}

	ret = set_u32 (handle, "sleep_interval", config.sleep_interval_ms);
	if (ret != ESP_OK) {
		goto cleanup;
	}

	ret = set_u32 (handle, "stationary_interval", config.stationary_interval_ms);
	if (ret != ESP_OK) {
		goto cleanup;
	}

	ret = set_u8 (handle, "tx_power", config.tx_power);
	if (ret != ESP_OK) {
		goto cleanup;
	}

	ret = set_u8 (handle, "spreading_factor", config.spreading_factor);
	if (ret != ESP_OK) {
		goto cleanup;
	}

	ret = set_str (handle, "device_name", config.device_name);
	if (ret != ESP_OK) {
		goto cleanup;
	}

	ret = set_u8 (handle, "zone_count", config.zone_count);
	if (ret != ESP_OK) {
		goto cleanup;
	}

	// Save each configured geofence zone. Zone keys follow "zone{N}_lat/lon/rad/name" pattern.
	// Only zones up to zone_count are persisted; others remain stale in NVS (harmless on reload).
	for (uint8_t i = 0; i < config.zone_count && i < MAX_GEOFENCE_ZONES; i++) {
		char key[16];
		snprintf (key, sizeof (key), "zone%d_lat", i);
		ret = set_u32 (handle, key, (uint32_t)config.zones[i].center.latitude);
		if (ret != ESP_OK) {
			goto cleanup;
		}

		snprintf (key, sizeof (key), "zone%d_lon", i);
		ret = set_u32 (handle, key, (uint32_t)config.zones[i].center.longitude);
		if (ret != ESP_OK) {
			goto cleanup;
		}

		snprintf (key, sizeof (key), "zone%d_rad", i);
		ret = set_u32 (handle, key, config.zones[i].radius_m);
		if (ret != ESP_OK) {
			goto cleanup;
		}

		snprintf (key, sizeof (key), "zone%d_name", i);
		ret = set_str (handle, key, config.zones[i].name);
		if (ret != ESP_OK) {
			goto cleanup;
		}
	}

	// Commit writes atomically. Until commit, changes are buffered in RAM only.
	ret = nvs_commit (handle);
	if (ret != ESP_OK) {
		ESP_LOGE (TAG, "Failed to commit NVS: %s", esp_err_to_name (ret));
	} else {
		ESP_LOGI (TAG, "Config saved successfully");
	}

cleanup:
	nvs_close (handle);
	return ret;
}

esp_err_t
Config::get_device_id (uint32_t& device_id) {
	nvs_handle_t handle;
	esp_err_t ret = nvs_open (NVS_NS, NVS_READONLY, &handle);
	if (ret != ESP_OK) {
		return ret;
	}
	// Individual getters return ESP_ERR_NVS_NOT_FOUND if key missing.
	// Callers must handle this; Config::load() applies defaults instead.
	ret = get_u32 (handle, "device_id", device_id);
	nvs_close (handle);
	return ret;
}

esp_err_t
Config::set_device_id (uint32_t device_id) {
	nvs_handle_t handle;
	esp_err_t ret = nvs_open (NVS_NS, NVS_READWRITE, &handle);
	if (ret != ESP_OK) {
		return ret;
	}
	ret = set_u32 (handle, "device_id", device_id);
	nvs_close (handle);
	return ret;
}

esp_err_t
Config::get_sleep_interval (uint32_t& interval_ms) {
	nvs_handle_t handle;
	esp_err_t ret = nvs_open (NVS_NS, NVS_READONLY, &handle);
	if (ret != ESP_OK) {
		return ret;
	}
	ret = get_u32 (handle, "sleep_interval", interval_ms);
	nvs_close (handle);
	return ret;
}

esp_err_t
Config::set_sleep_interval (uint32_t interval_ms) {
	nvs_handle_t handle;
	esp_err_t ret = nvs_open (NVS_NS, NVS_READWRITE, &handle);
	if (ret != ESP_OK) {
		return ret;
	}
	ret = set_u32 (handle, "sleep_interval", interval_ms);
	nvs_close (handle);
	return ret;
}

esp_err_t
Config::get_stationary_interval (uint32_t& interval_ms) {
	nvs_handle_t handle;
	esp_err_t ret = nvs_open (NVS_NS, NVS_READONLY, &handle);
	if (ret != ESP_OK) {
		return ret;
	}
	ret = get_u32 (handle, "stationary_interval", interval_ms);
	nvs_close (handle);
	return ret;
}

esp_err_t
Config::set_stationary_interval (uint32_t interval_ms) {
	nvs_handle_t handle;
	esp_err_t ret = nvs_open (NVS_NS, NVS_READWRITE, &handle);
	if (ret != ESP_OK) {
		return ret;
	}
	ret = set_u32 (handle, "stationary_interval", interval_ms);
	nvs_close (handle);
	return ret;
}

esp_err_t
Config::get_tx_power (uint8_t& tx_power) {
	nvs_handle_t handle;
	esp_err_t ret = nvs_open (NVS_NS, NVS_READONLY, &handle);
	if (ret != ESP_OK) {
		return ret;
	}
	ret = get_u8 (handle, "tx_power", tx_power);
	nvs_close (handle);
	return ret;
}

esp_err_t
Config::set_tx_power (uint8_t tx_power) {
	nvs_handle_t handle;
	esp_err_t ret = nvs_open (NVS_NS, NVS_READWRITE, &handle);
	if (ret != ESP_OK) {
		return ret;
	}
	ret = set_u8 (handle, "tx_power", tx_power);
	nvs_close (handle);
	return ret;
}

esp_err_t
Config::get_spreading_factor (uint8_t& sf) {
	nvs_handle_t handle;
	esp_err_t ret = nvs_open (NVS_NS, NVS_READONLY, &handle);
	if (ret != ESP_OK) {
		return ret;
	}
	ret = get_u8 (handle, "spreading_factor", sf);
	nvs_close (handle);
	return ret;
}

esp_err_t
Config::set_spreading_factor (uint8_t sf) {
	nvs_handle_t handle;
	esp_err_t ret = nvs_open (NVS_NS, NVS_READWRITE, &handle);
	if (ret != ESP_OK) {
		return ret;
	}
	ret = set_u8 (handle, "spreading_factor", sf);
	nvs_close (handle);
	return ret;
}

esp_err_t
Config::get_device_name (char* name, size_t max_len) {
	nvs_handle_t handle;
	esp_err_t ret = nvs_open (NVS_NS, NVS_READONLY, &handle);
	if (ret != ESP_OK) {
		return ret;
	}
	ret = get_str (handle, "device_name", name, max_len);
	nvs_close (handle);
	return ret;
}

esp_err_t
Config::set_device_name (const char* name) {
	nvs_handle_t handle;
	esp_err_t ret = nvs_open (NVS_NS, NVS_READWRITE, &handle);
	if (ret != ESP_OK) {
		return ret;
	}
	ret = set_str (handle, "device_name", name);
	nvs_close (handle);
	return ret;
}

esp_err_t
Config::get_u32 (nvs_handle_t handle, const char* key, uint32_t& value) {
	return nvs_get_u32 (handle, key, &value);
}

esp_err_t
Config::set_u32 (nvs_handle_t handle, const char* key, uint32_t value) {
	return nvs_set_u32 (handle, key, value);
}

esp_err_t
Config::get_u8 (nvs_handle_t handle, const char* key, uint8_t& value) {
	return nvs_get_u8 (handle, key, &value);
}

esp_err_t
Config::set_u8 (nvs_handle_t handle, const char* key, uint8_t value) {
	return nvs_set_u8 (handle, key, value);
}

esp_err_t
Config::get_str (nvs_handle_t handle, const char* key, char* value, size_t max_len) {
	size_t len = max_len;
	esp_err_t ret = nvs_get_str (handle, key, value, &len);
	// NVS string getter returns ESP_ERR_NVS_NOT_FOUND if key absent.
	// For device_name specifically, fall back to default rather than propagating error.
	if (ret == ESP_ERR_NVS_NOT_FOUND) {
		strlcpy (value, DEFAULT_DEVICE_NAME, max_len);
		return ESP_OK;
	}
	return ret;
}

esp_err_t
Config::set_str (nvs_handle_t handle, const char* key, const char* value) {
	return nvs_set_str (handle, key, value);
}
