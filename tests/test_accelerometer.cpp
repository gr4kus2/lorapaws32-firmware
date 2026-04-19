#include "catch2/catch_all.hpp"
#include "accelerometer.hpp"
#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "driver/i2c_master_mock.h"
#include "esp_sleep.h"
#include "driver/gpio_isr.h"

TEST_CASE("Accelerometer WHOAMI validation", "[accelerometer]") {
    mock_i2c::reset_i2c_mock();
    mock_gpio::reset_gpio_mock();
    mock_esp_sleep::reset_esp_sleep_mock();

    SECTION("init returns ESP_OK when WHOAMI is 0x33") {
        mock_i2c::set_read_reg_value(0x33);
        auto acc = Accelerometer(I2C_NUM_0, GPIO_NUM_0);
        esp_err_t ret = acc.init();
        REQUIRE(ret == ESP_OK);
    }

    SECTION("init returns error when WHOAMI read fails") {
        mock_i2c::set_read_reg_should_fail(true);
        auto acc = Accelerometer(I2C_NUM_0, GPIO_NUM_0);
        esp_err_t ret = acc.init();
        REQUIRE(ret != ESP_OK);
    }

    SECTION("init returns error when WHOAMI is wrong") {
        mock_i2c::set_read_reg_value(0x00);
        auto acc = Accelerometer(I2C_NUM_0, GPIO_NUM_0);
        esp_err_t ret = acc.init();
        REQUIRE(ret == ESP_ERR_NOT_FOUND);
    }
}

TEST_CASE("Accelerometer motion detection", "[accelerometer]") {
    mock_i2c::reset_i2c_mock();
    mock_gpio::reset_gpio_mock();
    mock_esp_sleep::reset_esp_sleep_mock();

    SECTION("has_motion returns true when GPIO is high") {
        mock_i2c::set_read_reg_value(0x33);
        auto acc = Accelerometer(I2C_NUM_0, GPIO_NUM_0);
        REQUIRE(acc.init() == ESP_OK);

        mock_gpio::gpio_set_next_get_level(GPIO_NUM_0, 1);
        REQUIRE(acc.has_motion() == true);
    }

    SECTION("has_motion returns false when GPIO is low") {
        mock_i2c::set_read_reg_value(0x33);
        auto acc = Accelerometer(I2C_NUM_0, GPIO_NUM_0);
        REQUIRE(acc.init() == ESP_OK);

        mock_gpio::gpio_set_next_get_level(GPIO_NUM_0, 0);
        REQUIRE(acc.has_motion() == false);
    }
}

TEST_CASE("Accelerometer wakeup", "[accelerometer]") {
    mock_i2c::reset_i2c_mock();
    mock_gpio::reset_gpio_mock();
    mock_esp_sleep::reset_esp_sleep_mock();

    SECTION("is_wakeup_source returns true when GPIO wakeup caused wake") {
        mock_i2c::set_read_reg_value(0x33);
        auto acc = Accelerometer(I2C_NUM_0, GPIO_NUM_0);
        REQUIRE(acc.init() == ESP_OK);

        mock_esp_sleep::set_wakeup_causes(ESP_SLEEP_WAKEUP_GPIO);
        REQUIRE(acc.is_wakeup_source() == true);
    }

    SECTION("is_wakeup_source returns false when no GPIO wakeup") {
        mock_i2c::set_read_reg_value(0x33);
        auto acc = Accelerometer(I2C_NUM_0, GPIO_NUM_0);
        REQUIRE(acc.init() == ESP_OK);

        mock_esp_sleep::set_wakeup_causes(0);
        REQUIRE(acc.is_wakeup_source() == false);
    }
}
