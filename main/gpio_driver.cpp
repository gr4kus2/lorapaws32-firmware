#include "gpio_driver.hpp"
#include "esp_log.h"

static const char* TAG = "gpio_driver";

GpioDriver::GpioDriver (gpio_num_t pin, gpio_mode_t mode) : pin_ (pin) {
	// Configure GPIO with default settings (no pull, no interrupt)
	gpio_config_t config = {
		.pin_bit_mask = 1ULL << pin,      // Target specific pin via bit mask
		.mode = mode,                      // Set direction: input, output, etc.
		.pull_up_en = GPIO_PULLUP_DISABLE, // No internal pull-up
		.pull_down_en = GPIO_PULLDOWN_DISABLE, // No internal pull-down
		.intr_type = GPIO_INTR_DISABLE,    // Interrupts disabled by default
	};
	ESP_ERROR_CHECK (gpio_config (&config));
}

int
GpioDriver::get_level () const {
	// Read current digital input level (0 or 1)
	return gpio_get_level (pin_);
}

esp_err_t
GpioDriver::set_mode (gpio_mode_t mode) {
	// Reconfigure pin mode at runtime (e.g., switch input to output)
	gpio_config_t config = {
		.pin_bit_mask = 1ULL << pin_,      // Target this driver's assigned pin
		.mode = mode,                      // New mode from parameter
		.pull_up_en = GPIO_PULLUP_DISABLE, // Maintain default pull configuration
		.pull_down_en = GPIO_PULLDOWN_DISABLE,
		.intr_type = GPIO_INTR_DISABLE,
	};
	return gpio_config (&config);
}
