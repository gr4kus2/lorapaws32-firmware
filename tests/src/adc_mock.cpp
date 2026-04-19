#include "driver/adc_oneshot.h"

namespace mock_adc {

static bool initialized = false;
static int unit_id = 0;
static int channel_configured = -1;
static int next_raw_value = 2048;
static bool read_should_fail = false;
static adc_oneshot_unit_handle_t unit_handle = nullptr;

void reset_adc_mock() {
    initialized = false;
    unit_id = 0;
    channel_configured = -1;
    next_raw_value = 2048;
    read_should_fail = false;
    unit_handle = nullptr;
}

void set_next_raw_value(int value) {
    next_raw_value = value;
}

void set_read_should_fail(bool fail) {
    read_should_fail = fail;
}

int get_last_channel() {
    return channel_configured;
}

bool is_initialized() {
    return initialized;
}

adc_oneshot_unit_handle_t get_unit_handle() {
    return unit_handle;
}

}

extern "C" {

int adc_oneshot_new_unit(const adc_oneshot_unit_init_cfg_t* init_config, adc_oneshot_unit_handle_t* out_handle) {
    using namespace mock_adc;
    if (init_config == nullptr || out_handle == nullptr) {
        return ESP_ERR_INVALID_ARG;
    }
    initialized = true;
    unit_id = init_config->unit_id;
    unit_handle = &unit_handle;
    *out_handle = unit_handle;
    return ESP_OK;
}

int adc_oneshot_config_channel(adc_oneshot_unit_handle_t handle, adc_channel_t channel, const adc_oneshot_chan_cfg_t* config) {
    using namespace mock_adc;
    (void)handle;
    if (config == nullptr) {
        return ESP_ERR_INVALID_ARG;
    }
    channel_configured = channel;
    return ESP_OK;
}

int adc_oneshot_read(adc_oneshot_unit_handle_t handle, adc_channel_t channel, int* out_raw) {
    using namespace mock_adc;
    (void)handle;
    if (out_raw == nullptr) {
        return ESP_ERR_INVALID_ARG;
    }
    if (read_should_fail) {
        return ESP_ERR_INVALID_STATE;
    }
    *out_raw = next_raw_value;
    return ESP_OK;
}

int adc_oneshot_del_unit(adc_oneshot_unit_handle_t handle) {
    using namespace mock_adc;
    (void)handle;
    initialized = false;
    return ESP_OK;
}

}
