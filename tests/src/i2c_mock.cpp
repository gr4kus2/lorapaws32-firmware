#include "driver/i2c_master.h"

namespace mock_i2c {

struct BusState {
    i2c_master_bus_config_t config;
    bool initialized = false;
};

struct DeviceState {
    i2c_device_config_t config;
    bool added = false;
};

struct TransmitState {
    uint8_t last_reg_write = 0;
    uint8_t last_value_write = 0;
    uint8_t last_transmit_reg = 0;
    uint8_t transmit_reg_return = 0;
    uint8_t read_reg_value = 0;
    bool read_reg_valid = true;
    bool transmit_should_fail = false;
    bool receive_should_fail = false;
};

static BusState bus_state;
static DeviceState device_state;
static TransmitState transmit_state;

void reset_i2c_mock() {
    bus_state = {};
    device_state = {};
    transmit_state = {};
}

void i2c_master_bus_config_default(i2c_master_bus_config_t* conf) {
    conf->i2c_port = I2C_NUM_0;
    conf->sda_io_num = 0;
    conf->scl_io_num = 1;
    conf->clk_source = I2C_CLK_SRC_DEFAULT;
    conf->glitch_ignore_cnt = 7;
    conf->intr_priority = 0;
    conf->trans_queue_depth = 0;
    conf->flags.enable_internal_pullup = true;
    conf->flags.allow_pd = false;
}

void i2c_device_config_default(i2c_device_config_t* conf) {
    conf->dev_addr_length = I2C_ADDR_BIT_LEN_7;
    conf->device_address = 0x19;
    conf->scl_speed_hz = 400000;
    conf->scl_wait_us = 0;
    conf->flags.disable_ack_check = false;
}

void set_read_reg_value(uint8_t value) {
    transmit_state.read_reg_value = value;
}

void set_read_reg_should_fail(bool fail) {
    transmit_state.read_reg_valid = !fail;
}

void set_transmit_should_fail(bool fail) {
    transmit_state.transmit_should_fail = fail;
}

void set_receive_should_fail(bool fail) {
    transmit_state.receive_should_fail = fail;
}

uint8_t get_last_reg_write() {
    return transmit_state.last_reg_write;
}

uint8_t get_last_value_write() {
    return transmit_state.last_value_write;
}

uint8_t get_last_transmit_reg() {
    return transmit_state.last_transmit_reg;
}

}

extern "C" {

int i2c_new_master_bus(const i2c_master_bus_config_t* bus_config, i2c_master_bus_handle_t* bus_handle) {
    using namespace mock_i2c;
    if (bus_config == nullptr || bus_handle == nullptr) {
        return ESP_ERR_INVALID_ARG;
    }
    bus_state.config = *bus_config;
    bus_state.initialized = true;
    *bus_handle = &bus_state;
    return ESP_OK;
}

int i2c_master_bus_add_device(i2c_master_bus_handle_t bus_handle, const i2c_device_config_t* dev_config, i2c_master_dev_handle_t* dev_handle) {
    using namespace mock_i2c;
    (void)bus_handle;
    if (dev_config == nullptr || dev_handle == nullptr) {
        return ESP_ERR_INVALID_ARG;
    }
    device_state.config = *dev_config;
    device_state.added = true;
    *dev_handle = &device_state;
    return ESP_OK;
}

int i2c_master_transmit(i2c_master_dev_handle_t dev_handle, const uint8_t* data, size_t size, TickType_t timeout) {
    using namespace mock_i2c;
    (void)dev_handle;
    (void)timeout;
    if (data == nullptr || size == 0) {
        return ESP_ERR_INVALID_ARG;
    }
    if (transmit_state.transmit_should_fail) {
        return ESP_ERR_INVALID_ARG;
    }
    transmit_state.last_transmit_reg = data[0];
    if (size >= 2) {
        transmit_state.last_reg_write = data[0];
        transmit_state.last_value_write = data[1];
    }
    return ESP_OK;
}

int i2c_master_receive(i2c_master_dev_handle_t dev_handle, uint8_t* data, size_t size, TickType_t timeout) {
    using namespace mock_i2c;
    (void)dev_handle;
    (void)timeout;
    if (data == nullptr || size == 0) {
        return ESP_ERR_INVALID_ARG;
    }
    if (transmit_state.receive_should_fail || !transmit_state.read_reg_valid) {
        return ESP_ERR_INVALID_ARG;
    }
    if (size == 1) {
        data[0] = transmit_state.read_reg_value;
    } else {
        for (size_t i = 0; i < size; i++) {
            data[i] = transmit_state.read_reg_value;
        }
    }
    return ESP_OK;
}

int i2c_del_master_bus(i2c_master_bus_handle_t bus_handle) {
    using namespace mock_i2c;
    (void)bus_handle;
    bus_state.initialized = false;
    return ESP_OK;
}

}
