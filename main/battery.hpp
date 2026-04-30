/**
 * @file battery.hpp
 * @brief Battery voltage monitoring via ADC
 *
 * Reads battery voltage through voltage divider (100k/100k) to ADC.
 * Converts reading to percentage using linear interpolation:
 * - 3000mV = 0% (empty)
 * - 4200mV = 100% (full)
 *
 * ADC reference: 1100mV, resolution: 4095 counts (12-bit)
 *
 * @note The battery ADC driver uses a voltage divider (R1=100k, R2=100k) to scale
 * the LiPo battery voltage (3.0V-4.2V) into the ESP32 ADC input range. The 1:2
 * divider ratio allows measurement up to ~4.4V while the 1100mV internal reference
 * provides stable readings independent of supply voltage fluctuations. ADC attenuation
 * of 12dB extends the input range to approximately 3.3V, accommodating the divided
 * battery voltage safely.
 */

#pragma once

#include "esp_adc/adc_oneshot.h"
#include "esp_err.h"
#include "esp_log.h"
#include <cstdint>
#include <optional>

constexpr adc_unit_t BATTERY_ADC_UNIT = ADC_UNIT_1;
constexpr adc_channel_t BATTERY_ADC_CHANNEL = ADC_CHANNEL_0;
constexpr uint32_t BATTERY_DIVIDER_R1_OHMS = 100000;
constexpr uint32_t BATTERY_DIVIDER_R2_OHMS = 100000;
constexpr uint32_t BATTERY_ADC_MAX = 4095;
constexpr uint32_t BATTERY_ADC_VREF_MV = 1100;
constexpr uint32_t BATTERY_FULL_SCALE_MV = 4200;
constexpr uint32_t BATTERY_EMPTY_SCALE_MV = 3000;

class BatteryDriver {
  public:
	BatteryDriver () : initialized_ (false) {}

	esp_err_t init ();
	esp_err_t deinit ();

	/// @return Battery voltage in millivolts, or std::nullopt if read failed
	std::optional<uint16_t> read_voltage_mv ();
	/// @return Battery percentage (0-100), or std::nullopt if read failed
	std::optional<uint8_t> read_percentage ();

  private:
	adc_oneshot_unit_handle_t adc_handle_;
	bool initialized_;
};
