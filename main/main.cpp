/**
 * @file main.cpp
 * @brief ESP32 Pet Tracker application entry point
 *
 * Pet tracker firmware that:
 * - Acquires GPS location via UART
 * - Transmits location data over LoRa SX1262
 * - Supports deep sleep between transmissions
 * - Button press to toggle LED and trigger transmission
 *
 * Initialization order (dependencies):
 *   1. LED driver (always needed for status)
 *   2. GPS driver (UART)
 *   3. LoRa driver (SPI)
 *   4. Accelerometer (I2C)
 *   5. BLE server
 *   6. Battery driver (ADC)
 *   7. State machine (orchestrates all above)
 */

#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_sleep.h"
#include "esp_task_wdt.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdio.h>

#include "accelerometer.hpp"
#include "battery.hpp"
#include "board_config.h"
#include "button_handler.hpp"
#include "deep_sleep.hpp"
#include "gpio_driver.hpp"
#include "gps.hpp"
#include "led_driver.hpp"
#include "lora/sx1262.hpp"
#include "state_machine.hpp"

/** @brief Logging tag for this file */
static const char* TAG = "pet-tracker";

extern "C" void
app_main (void) {
	ESP_LOGI (TAG, "Starting pet tracker...");

	/* Status LED driver - controls LED for user feedback */
	static LedDriver led (BOARD_LED_PIN);

	/* GPS driver - u-blox NEO-6M on UART1 */
	static Gps gps (UART_NUM_1);
	esp_err_t gps_err = gps.init ();
	if (gps_err != ESP_OK) {
		/* GPS failure is non-fatal - device may not be connected during development */
		ESP_LOGW (TAG, "GPS init failed (not connected?): %s", esp_err_to_name (gps_err));
	}

	/* LoRa driver - SX1262 on SPI2 with 8 pins (MOSI/MISO/SCK/NSS/RESET/BUSY/DIO1) */
	static LoRaDriver lora (spi_host_device_t::SPI2_HOST, BOARD_LORA_MOSI_PIN,
							BOARD_LORA_MISO_PIN, BOARD_LORA_SCK_PIN, BOARD_LORA_NSS_PIN,
							BOARD_LORA_RESET_PIN, BOARD_LORA_BUSY_PIN, BOARD_LORA_DIO1_PIN);
	esp_err_t lora_err = lora.init ();
	if (lora_err != ESP_OK) {
		/* LoRa failure is fatal - cannot transmit location */
		ESP_LOGE (TAG, "LoRa init failed: %s", esp_err_to_name (lora_err));
	}

	/* Accelerometer - LIS3DH on I2C0 with motion interrupt on GPIO */
	static Accelerometer accel (I2C_NUM_0, BOARD_ACCEL_INT_PIN);
	esp_err_t accel_err = accel.init ();
	if (accel_err != ESP_OK) {
		/* Accelerometer failure is non-fatal - motion detection disabled */
		ESP_LOGW (TAG, "Accelerometer init failed (not connected?): %s",
				  esp_err_to_name (accel_err));
	} else {
		/* Enable motion interrupt at 2000mg threshold (2g) */
		accel.enable_motion_interrupt (2000);
	}

	/* BLE server - GATT server for location data and alerts */
	static BleServer ble;
	esp_err_t ble_err = ble.init ();
	if (ble_err != ESP_OK) {
		ESP_LOGW (TAG, "BLE init failed (not connected?): %s", esp_err_to_name (ble_err));
	} else {
		/* Start advertising after successful init */
		esp_err_t start_err = ble.start ();
		if (start_err != ESP_OK) {
			ESP_LOGW (TAG, "BLE start failed: %s", esp_err_to_name (start_err));
		}
	}

	/* Battery driver - ADC on GPIO with 100k/100k voltage divider */
	static BatteryDriver battery;
	esp_err_t battery_err = battery.init ();
	if (battery_err != ESP_OK) {
		ESP_LOGW (TAG, "Battery init failed (not connected?): %s",
				  esp_err_to_name (battery_err));
	}

	/* State machine - main application logic orchestrating all drivers */
	static TrackerStateMachine state_machine (gps, lora, accel, ble, led, battery);
	esp_err_t sm_err = state_machine.init ();
	if (sm_err != ESP_OK) {
		ESP_LOGE (TAG, "State machine init failed: %s", esp_err_to_name (sm_err));
	}

	ESP_LOGI (TAG, "Pet tracker initialized, entering main loop");

	/* Configure task watchdog timer - catches hangs in state machine */
	esp_task_wdt_config_t wdt_config = {
		.timeout_ms = BOARD_WDT_TIMEOUT_MS,
		.idle_core_mask = 0, /* Single-core app, no specific core affinity */
		.trigger_panic = true, /* Panic on watchdog timeout for debugging */
	};
	esp_task_wdt_init (&wdt_config);
	esp_task_wdt_add (NULL); /* Add current task (app_main) to watchdog */

	ESP_LOGI (TAG, "Watchdog initialized with %ums timeout", BOARD_WDT_TIMEOUT_MS);

	/* Main loop - runs forever, resets watchdog each iteration */
	while (true) {
		esp_task_wdt_reset (); /* Pet the dog */
		state_machine.run (); /* Execute state machine logic */
		vTaskDelay (pdMS_TO_TICKS (1000)); /* 1 second loop period */
	}
}
