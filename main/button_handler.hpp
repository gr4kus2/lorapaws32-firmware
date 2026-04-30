/**
 * @file button_handler.hpp
 * @brief Software-debounced button input handler
 *
 * Implements simple debouncing via time-based comparison:
 * - Tracks last button press timestamp
 * - Ignores transitions within debounce window
 * - Returns true only on valid press detection
 *
 * Default debounce: 200ms (200000 microseconds)
 *
 * @note Button debounce uses time-based sampling rather than interrupt-driven detection
 * to avoid ISR overhead for simple use cases. For interrupt-driven operation, install
 * a GPIO ISR handler and call check_pressed() from the ISR context. The debounce timer
 * (esp_timer_get_time) provides microsecond resolution sufficient for mechanical
 * switch bounce periods (typically 5-30ms).
 */

#pragma once

#include "driver/gpio.h"
#include "esp_timer.h"

/**
 * @brief Button handler with software debouncing
 */
class ButtonHandler {
  public:
	/**
	 * @brief Construct a ButtonHandler
	 * @param pin GPIO pin connected to button
	 * @param debounce_us Debounce time in microseconds (default 200ms)
	 */
	ButtonHandler (gpio_num_t pin, int64_t debounce_us = 200000);

	/**
	 * @brief Check if button was pressed (with debouncing)
	 * @return true if button press detected, false otherwise
	 */
	bool check_pressed ();

  private:
	gpio_num_t pin_;
	int64_t debounce_us_;
	int64_t last_press_time_;
};
