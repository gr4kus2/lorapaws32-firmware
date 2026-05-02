#include "gpio_driver.hpp"
#include "esp_log.h"

static const char* TAG = "gpio_driver";

/** 
 * @brief Construct a GPIO driver.
 * 
 * @param pin GPIO pin number
 * @param mode Initial GPIO mode
 * 
 * Configures GPIO with default settings:
 * - No internal pull-up/pull-down.
 * - Interrupts disabled.
*/
GpioDriver::GpioDriver (gpio_num_t pin, gpio_mode_t mode) : pin_ (pin) {
	gpio_config_t config = {
		.pin_bit_mask = 1ULL << pin,      // Target specific pin via bit mask
		.mode = mode,                      // Set direction: input, output, etc.
		.pull_up_en = GPIO_PULLUP_DISABLE, // No internal pull-up
		.pull_down_en = GPIO_PULLDOWN_DISABLE, // No internal pull-down
		.intr_type = GPIO_INTR_DISABLE,    // Interrupts disabled by default
	};
	ESP_ERROR_CHECK (gpio_config (&config));
}

/**
 * @brief Read current digital input level
 * 
 * @return 0 or 1
 */
int
GpioDriver::get_level () const {
	return gpio_get_level (pin_);
}

/**
 * @brief Reconfigure pin mode at runtime (e.g., switch input to output)
 * 
 * @param mode New GPIO mode (input, output, etc.)
 * 
 * @return ESP_OK on success, error code otherwise
 */
esp_err_t
GpioDriver::set_mode (gpio_mode_t mode) {
	gpio_config_t config = {
		.pin_bit_mask = 1ULL << pin_,      // Target this driver's assigned pin
		.mode = mode,                      // New mode from parameter
		.pull_up_en = GPIO_PULLUP_DISABLE, // Maintain default pull configuration
		.pull_down_en = GPIO_PULLDOWN_DISABLE,
		.intr_type = GPIO_INTR_DISABLE,
	};
	return gpio_config (&config);
}
