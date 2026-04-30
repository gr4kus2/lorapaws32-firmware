#include "led_driver.hpp"
#include "esp_log.h"

static const char* TAG = "led_driver";

LedDriver::LedDriver (gpio_num_t pin) : GpioDriver (pin, GPIO_MODE_OUTPUT) {
	ESP_LOGD (TAG, "LED driver initialized on GPIO %d", pin);
}

void
LedDriver::on () {
	// Drive GPIO high to turn LED on (assumes active-high configuration)
	ESP_ERROR_CHECK (gpio_set_level (pin_, 1));
	state_ = true;
}

void
LedDriver::off () {
	// Drive GPIO low to turn LED off
	ESP_ERROR_CHECK (gpio_set_level (pin_, 0));
	state_ = false;
}

void
LedDriver::toggle () {
	// Invert current state without GPIO read (state tracked locally)
	state_ = !state_;
	ESP_ERROR_CHECK (gpio_set_level (pin_, state_ ? 1 : 0));
}
