#include "esp_sleep.h"
#include "esp_err.h"

namespace mock_esp_sleep {

static uint32_t wakeup_causes = 0;
static bool gpio_wakeup_enabled = false;
static gpio_num_t last_wakeup_gpio = 0;
static int last_wakeup_intr_type = 0;

void reset_esp_sleep_mock() {
    wakeup_causes = 0;
    gpio_wakeup_enabled = false;
    last_wakeup_gpio = 0;
    last_wakeup_intr_type = 0;
}

void set_wakeup_causes(uint32_t causes) {
    wakeup_causes = causes;
}

void set_gpio_wakeup_enabled(bool enabled) {
    gpio_wakeup_enabled = enabled;
}

gpio_num_t get_last_wakeup_gpio() {
    return last_wakeup_gpio;
}

int get_last_wakeup_intr_type() {
    return last_wakeup_intr_type;
}

}

extern "C" {

esp_sleep_source_t esp_sleep_get_wakeup_causes(void) {
    using namespace mock_esp_sleep;
    return wakeup_causes;
}

esp_err_t esp_sleep_enable_gpio_wakeup(void) {
    using namespace mock_esp_sleep;
    gpio_wakeup_enabled = true;
    return ESP_OK;
}

esp_err_t gpio_wakeup_enable(gpio_num_t gpio_num, int intr_type) {
    using namespace mock_esp_sleep;
    last_wakeup_gpio = gpio_num;
    last_wakeup_intr_type = intr_type;
    return ESP_OK;
}

}
