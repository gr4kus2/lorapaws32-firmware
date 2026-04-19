#ifndef TEST_MOCKS_ESP_SLEEP_H
#define TEST_MOCKS_ESP_SLEEP_H

#include <stdint.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ESP_SLEEP_WAKEUP_GPIO 0x01
#define ESP_SLEEP_WAKEUP_ALL 0xFFFF

typedef uint32_t esp_sleep_source_t;
typedef int gpio_num_t;

#define GPIO_INTR_HIGH_LEVEL 1

esp_sleep_source_t esp_sleep_get_wakeup_causes(void);
esp_err_t esp_sleep_enable_gpio_wakeup(void);
esp_err_t gpio_wakeup_enable(gpio_num_t gpio_num, int intr_type);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
namespace mock_esp_sleep {
void reset_esp_sleep_mock();
void set_wakeup_causes(uint32_t causes);
}
#endif

#endif
