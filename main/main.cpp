/**
 * @file main.cpp
 * @brief ESP32 Pet Tracker application entry point
 *
 * Pet tracker firmware that:
 * - Acquires GPS location via UART
 * - Transmits location data over LoRa SX1262
 * - Supports deep sleep between transmissions
 * - Button press to toggle LED and trigger transmission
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

static const char* TAG = "pet-tracker";

extern "C" void
app_main (void) {
	ESP_LOGI (TAG, "Starting pet tracker...");

	static LedDriver led (BOARD_LED_PIN);

	static Gps gps (UART_NUM_1);
	esp_err_t gps_err = gps.init ();
	if (gps_err != ESP_OK) {
		ESP_LOGW (TAG, "GPS init failed (not connected?): %s", esp_err_to_name (gps_err));
	}

	static LoRaDriver lora (spi_host_device_t::SPI2_HOST, BOARD_LORA_MOSI_PIN, BOARD_LORA_MISO_PIN,
							BOARD_LORA_SCK_PIN, BOARD_LORA_NSS_PIN, BOARD_LORA_RESET_PIN,
							BOARD_LORA_BUSY_PIN, BOARD_LORA_DIO1_PIN);
	esp_err_t lora_err = lora.init ();
	if (lora_err != ESP_OK) {
		ESP_LOGE (TAG, "LoRa init failed: %s", esp_err_to_name (lora_err));
	}

	static Accelerometer accel (I2C_NUM_0, BOARD_ACCEL_INT_PIN);
	esp_err_t accel_err = accel.init ();
	if (accel_err != ESP_OK) {
		ESP_LOGW (TAG, "Accelerometer init failed (not connected?): %s", esp_err_to_name (accel_err));
	} else {
		accel.enable_motion_interrupt (2000);
	}

	static BleServer ble;
	esp_err_t ble_err = ble.init ();
	if (ble_err != ESP_OK) {
		ESP_LOGW (TAG, "BLE init failed (not connected?): %s", esp_err_to_name (ble_err));
	} else {
		esp_err_t start_err = ble.start ();
		if (start_err != ESP_OK) {
			ESP_LOGW (TAG, "BLE start failed: %s", esp_err_to_name (start_err));
		}
	}

	static BatteryDriver battery;
	esp_err_t battery_err = battery.init ();
	if (battery_err != ESP_OK) {
		ESP_LOGW (TAG, "Battery init failed (not connected?): %s", esp_err_to_name (battery_err));
	}

	static TrackerStateMachine state_machine (gps, lora, accel, ble, led, battery);
	esp_err_t sm_err = state_machine.init ();
	if (sm_err != ESP_OK) {
		ESP_LOGE (TAG, "State machine init failed: %s", esp_err_to_name (sm_err));
	}

	ESP_LOGI (TAG, "Pet tracker initialized, entering main loop");

	esp_task_wdt_config_t wdt_config = {
		.timeout_ms = BOARD_WDT_TIMEOUT_MS,
		.idle_core_mask = 0,  /* Single-threaded app */
		.trigger_panic = true,
	};
	esp_task_wdt_init (&wdt_config);
	esp_task_wdt_add (NULL);

	ESP_LOGI (TAG, "Watchdog initialized with %ums timeout", BOARD_WDT_TIMEOUT_MS);

	while (true) {
		esp_task_wdt_reset ();
		state_machine.run ();
		vTaskDelay (pdMS_TO_TICKS (1000));
	}
}
