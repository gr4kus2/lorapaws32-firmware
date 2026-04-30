#include "button_handler.hpp"
#include <climits>

ButtonHandler::ButtonHandler (gpio_num_t pin, int64_t debounce_us)
	: pin_ (pin), debounce_us_ (debounce_us), last_press_time_ (-INT64_MAX) {}

bool
ButtonHandler::check_pressed () {
	// Capture current time from ESP-IDF's high-resolution timer (microseconds)
	int64_t now = esp_timer_get_time ();
	// Read GPIO level: 0 = pressed (active low, assuming pull-up), 1 = released
	int level = gpio_get_level (pin_);

	// Debounce logic: only register press if pin is LOW and debounce period has elapsed
	// This prevents multiple triggers from mechanical switch bounce during transitions
	if (level == 0 && (now - last_press_time_) > debounce_us_) {
		// Update timestamp to current time, enabling state machine transition tracking
		last_press_time_ = now;
		// Return true to signal valid button press to calling state machine
		return true;
	}
	// No valid press detected; caller continues current state machine state
	return false;
}
