/**
 * @file led_driver.hpp
 * @brief LED on/off/toggle control
 *
 * Extends GpioDriver with LED-specific operations:
 * - on(): Drive pin high (LED on if active-high)
 * - off(): Drive pin low
 * - toggle(): Invert current state
 *
 * Tracks internal state to avoid GPIO reads.
 *
 * @note This is the status LED driver for the LoRaPaws32 pet tracker.
 *       The LED provides visual feedback for device states including:
 *       - Solid ON: Device active, normal operation
 *       - Solid OFF: Device in deep sleep or powered off
 *       - Fast blink: GPS fix in progress (200ms on/off)
 *       - Slow blink: LoRa transmission active (500ms on/off)
 *       - Double blink: BLE pairing mode (two quick blinks, pause)
 *
 *       Pattern timing is controlled by the application layer using
 *       FreeRTOS timers. This driver provides the atomic on/off/toggle
 *       operations used to implement those patterns.
 */

#pragma once

#include "gpio_driver.hpp"

/**
 * @brief LED driver with on/off/toggle control
 */
class LedDriver : public GpioDriver {
  public:
	/**
	 * @brief Construct a LedDriver
	 * @param pin GPIO pin connected to LED (must be valid board GPIO)
	 * @note Construction cannot fail - pin is validated at compile time via board_config.h.
	 *       LED init is purely runtime GPIO configuration which ESP-IDF guarantees success.
	 */
	LedDriver (gpio_num_t pin);

	/**
	 * @brief Turn LED on
	 */
	void on ();

	/**
	 * @brief Turn LED off
	 */
	void off ();

	/**
	 * @brief Toggle LED state
	 */
	void toggle ();

	/**
	 * @brief Get current LED state
	 * @return true if on, false if off
	 */
	bool
	get_state () const {
		return state_;
	}

  private:
	bool state_ = false;
};
