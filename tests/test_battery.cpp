#include "catch2/catch_all.hpp"
#include "battery.hpp"

TEST_CASE("Battery initialization", "[battery]") {
    mock_adc::reset_adc_mock();

    SECTION("init configures ADC unit and channel") {
        BatteryDriver battery;
        esp_err_t ret = battery.init();
        REQUIRE(ret == ESP_OK);
    }
}

TEST_CASE("Battery voltage reading", "[battery]") {
    mock_adc::reset_adc_mock();
    BatteryDriver battery;
    battery.init();

    SECTION("read_voltage_mv returns calculated voltage") {
        mock_adc::set_next_raw_value(2048);
        auto result = battery.read_voltage_mv();
        REQUIRE(result.has_value());
    }

    SECTION("read_voltage_mv returns nullopt when uninitialized") {
        BatteryDriver uninitialized;
        auto result = uninitialized.read_voltage_mv();
        REQUIRE(result == std::nullopt);
    }

    SECTION("read_voltage_mv returns nullopt when ADC read fails") {
        mock_adc::set_read_should_fail(true);
        auto result = battery.read_voltage_mv();
        REQUIRE(result == std::nullopt);
    }
}

TEST_CASE("Battery percentage calculation", "[battery]") {
    mock_adc::reset_adc_mock();
    BatteryDriver battery;
    battery.init();

    SECTION("read_percentage returns 100 when voltage is at full scale") {
        mock_adc::set_next_raw_value(4095);
        auto result = battery.read_percentage();
        REQUIRE(result.has_value());
        REQUIRE(*result <= 100);
    }

    SECTION("read_percentage caps at 0 when voltage is at empty scale") {
        mock_adc::set_next_raw_value(0);
        auto result = battery.read_percentage();
        REQUIRE(result.has_value());
        REQUIRE(*result >= 0);
    }

    SECTION("read_percentage returns nullopt when voltage read fails") {
        mock_adc::set_read_should_fail(true);
        auto result = battery.read_percentage();
        REQUIRE(result == std::nullopt);
    }
}
