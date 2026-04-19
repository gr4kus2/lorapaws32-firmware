#include "driver/adc_oneshot.h"

namespace mock_adc {

struct UnitState {
    bool initialized = false;
    int unit_id = 0;
};

static UnitState unit_state;
static int channel_configured = -1;
static int next_raw_value = 2048;
static bool read_should_fail = false;

void reset_adc_mock() {
    unit_state = UnitState{};
    channel_configured = -1;
    next_raw_value = 2048;
    read_should_fail = false;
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
    return unit_state.initialized;
}

}

extern "C" {

int adc_oneshot_new_unit(const adc_oneshot_unit_init_cfg_t* init_config, adc_oneshot_unit_handle_t* out_handle) {
    using namespace mock_adc;
    if (init_config == nullptr || out_handle == nullptr) {
        return ESP_ERR_INVALID_ARG;
    }
    unit_state.initialized = true;
    unit_state.unit_id = init_config->unit_id;
    *out_handle = &unit_state;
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
    unit_state.initialized = false;
    return ESP_OK;
}

}
