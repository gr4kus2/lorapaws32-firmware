#include "catch2/catch_all.hpp"
#include "config.hpp"

namespace mock_nvs {
void reset_nvs_mock();
void set_u32(const char* key, uint32_t value);
void set_u8(const char* key, uint8_t value);
void set_str(const char* key, const char* value);
void set_init_erased(bool erased);
void set_initialize_should_fail(bool fail);
bool was_erase_called();
}

using namespace mock_nvs;

static constexpr uint32_t EXPECTED_DEVICE_ID = 0x12345678;
static constexpr uint32_t EXPECTED_SLEEP_INTERVAL_MS = 300000;
static constexpr uint32_t EXPECTED_STATIONARY_INTERVAL_MS = 600000;
static constexpr uint8_t EXPECTED_TX_POWER = 22;
static constexpr uint8_t EXPECTED_SPREADING_FACTOR = 7;

TEST_CASE("Config initialization", "[config]") {
    reset_nvs_mock();

    SECTION("init initializes NVS successfully") {
        set_initialize_should_fail(false);
        set_init_erased(false);
        esp_err_t ret = Config::init();
        REQUIRE(ret == ESP_OK);
    }

    SECTION("init erases and reinitializes when NVS has no free pages") {
        set_initialize_should_fail(true);
        set_init_erased(false);
        esp_err_t ret = Config::init();
        REQUIRE(ret == ESP_OK);
        REQUIRE(was_erase_called());
    }
}

TEST_CASE("Config load with defaults", "[config]") {
    reset_nvs_mock();
    set_initialize_should_fail(false);

    SECTION("load returns defaults when NVS is empty") {
        TrackerConfig config = {};
        esp_err_t ret = Config::load(config);
        REQUIRE(ret == ESP_OK);
        REQUIRE(config.device_id == EXPECTED_DEVICE_ID);
        REQUIRE(config.sleep_interval_ms == EXPECTED_SLEEP_INTERVAL_MS);
        REQUIRE(config.stationary_interval_ms == EXPECTED_STATIONARY_INTERVAL_MS);
        REQUIRE(config.tx_power == EXPECTED_TX_POWER);
        REQUIRE(config.spreading_factor == EXPECTED_SPREADING_FACTOR);
    }

    SECTION("load returns defaults when keys are missing") {
        TrackerConfig config = {};
        esp_err_t ret = Config::load(config);
        REQUIRE(ret == ESP_OK);
    }
}

TEST_CASE("Config load with stored values", "[config]") {
    reset_nvs_mock();
    set_initialize_should_fail(false);

    SECTION("load reads stored device_id") {
        set_u32("device_id", 0xDEADBEEF);
        TrackerConfig config = {};
        esp_err_t ret = Config::load(config);
        REQUIRE(ret == ESP_OK);
        REQUIRE(config.device_id == 0xDEADBEEF);
    }

    SECTION("load reads stored sleep_interval") {
        set_u32("sleep_interval", 60000);
        TrackerConfig config = {};
        esp_err_t ret = Config::load(config);
        REQUIRE(ret == ESP_OK);
        REQUIRE(config.sleep_interval_ms == 60000);
    }

    SECTION("load reads stored tx_power") {
        set_u8("tx_power", 14);
        TrackerConfig config = {};
        esp_err_t ret = Config::load(config);
        REQUIRE(ret == ESP_OK);
        REQUIRE(config.tx_power == 14);
    }

    SECTION("load reads stored spreading_factor") {
        set_u8("spreading_factor", 9);
        TrackerConfig config = {};
        esp_err_t ret = Config::load(config);
        REQUIRE(ret == ESP_OK);
        REQUIRE(config.spreading_factor == 9);
    }

    SECTION("load reads stored device_name") {
        set_str("device_name", "TestDevice");
        TrackerConfig config = {};
        esp_err_t ret = Config::load(config);
        REQUIRE(ret == ESP_OK);
        REQUIRE(std::string(config.device_name) == "TestDevice");
    }
}

TEST_CASE("Config zone handling", "[config]") {
    reset_nvs_mock();
    set_initialize_should_fail(false);

    SECTION("load sets default zone when zone_count is 0") {
        TrackerConfig config = {};
        esp_err_t ret = Config::load(config);
        REQUIRE(ret == ESP_OK);
        REQUIRE(config.zone_count == 1);
        REQUIRE(std::string(config.zones[0].name) == "Home");
    }

    SECTION("load reads stored zone_count") {
        set_u8("zone_count", 2);
        TrackerConfig config = {};
        esp_err_t ret = Config::load(config);
        REQUIRE(ret == ESP_OK);
        REQUIRE(config.zone_count == 2);
    }
}

TEST_CASE("Config save and load roundtrip", "[config]") {
    reset_nvs_mock();
    set_initialize_should_fail(false);

    SECTION("save persists values that load can read") {
        TrackerConfig to_save = {};
        to_save.device_id = 0x12345678;
        to_save.sleep_interval_ms = 120000;
        to_save.stationary_interval_ms = 240000;
        to_save.tx_power = 18;
        to_save.spreading_factor = 10;
        strlcpy(to_save.device_name, "SavedDevice", sizeof(to_save.device_name));

        esp_err_t save_ret = Config::save(to_save);
        REQUIRE(save_ret == ESP_OK);

        TrackerConfig loaded = {};
        esp_err_t load_ret = Config::load(loaded);
        REQUIRE(load_ret == ESP_OK);
        REQUIRE(loaded.device_id == to_save.device_id);
        REQUIRE(loaded.sleep_interval_ms == to_save.sleep_interval_ms);
        REQUIRE(loaded.stationary_interval_ms == to_save.stationary_interval_ms);
        REQUIRE(loaded.tx_power == to_save.tx_power);
        REQUIRE(loaded.spreading_factor == to_save.spreading_factor);
    }
}

TEST_CASE("Config getters and setters", "[config]") {
    reset_nvs_mock();
    set_initialize_should_fail(false);

    SECTION("get_device_id returns stored value") {
        set_u32("device_id", 0xABCDEF);
        uint32_t id = 0;
        esp_err_t ret = Config::get_device_id(id);
        REQUIRE(ret == ESP_OK);
        REQUIRE(id == 0xABCDEF);
    }

    SECTION("set_device_id stores value") {
        uint32_t id = 0x987654;
        Config::set_device_id(id);
        uint32_t retrieved = 0;
        esp_err_t ret = Config::get_device_id(retrieved);
        REQUIRE(ret == ESP_OK);
        REQUIRE(retrieved == id);
    }

    SECTION("get_sleep_interval returns stored value") {
        set_u32("sleep_interval", 90000);
        uint32_t interval = 0;
        esp_err_t ret = Config::get_sleep_interval(interval);
        REQUIRE(ret == ESP_OK);
        REQUIRE(interval == 90000);
    }

    SECTION("set_sleep_interval stores value") {
        Config::set_sleep_interval(180000);
        uint32_t retrieved = 0;
        esp_err_t ret = Config::get_sleep_interval(retrieved);
        REQUIRE(ret == ESP_OK);
        REQUIRE(retrieved == 180000);
    }

    SECTION("get_tx_power returns stored value") {
        set_u8("tx_power", 20);
        uint8_t power = 0;
        esp_err_t ret = Config::get_tx_power(power);
        REQUIRE(ret == ESP_OK);
        REQUIRE(power == 20);
    }

    SECTION("set_tx_power stores value") {
        Config::set_tx_power(15);
        uint8_t retrieved = 0;
        esp_err_t ret = Config::get_tx_power(retrieved);
        REQUIRE(ret == ESP_OK);
        REQUIRE(retrieved == 15);
    }

    SECTION("get_spreading_factor returns stored value") {
        set_u8("spreading_factor", 11);
        uint8_t sf = 0;
        esp_err_t ret = Config::get_spreading_factor(sf);
        REQUIRE(ret == ESP_OK);
        REQUIRE(sf == 11);
    }

    SECTION("set_spreading_factor stores value") {
        Config::set_spreading_factor(8);
        uint8_t retrieved = 0;
        esp_err_t ret = Config::get_spreading_factor(retrieved);
        REQUIRE(ret == ESP_OK);
        REQUIRE(retrieved == 8);
    }

    SECTION("get_device_name returns stored value") {
        set_str("device_name", "MyTracker");
        char name[32] = {};
        esp_err_t ret = Config::get_device_name(name, sizeof(name));
        REQUIRE(ret == ESP_OK);
        REQUIRE(std::string(name) == "MyTracker");
    }

    SECTION("set_device_name stores value") {
        Config::set_device_name("NewTracker");
        char retrieved[32] = {};
        esp_err_t ret = Config::get_device_name(retrieved, sizeof(retrieved));
        REQUIRE(ret == ESP_OK);
        REQUIRE(std::string(retrieved) == "NewTracker");
    }
}
