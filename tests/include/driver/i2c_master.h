#ifndef TEST_MOCKS_I2C_MASTER_H
#define TEST_MOCKS_I2C_MASTER_H

#include <stdint.h>
#include <cstddef>

typedef int i2c_port_t;
typedef void* i2c_master_bus_handle_t;
typedef void* i2c_master_dev_handle_t;

enum {
    I2C_NUM_0 = 0,
    I2C_NUM_1 = 1,
    I2C_ADDR_BIT_LEN_7 = 0,
    I2C_CLK_SRC_DEFAULT = 0,
};

static constexpr int portTICK_PERIOD_MS = 1;

constexpr inline TickType_t pdMS_TO_TICKS(int x) {
    return x / portTICK_PERIOD_MS;
}

typedef struct {
    int i2c_port;
    int sda_io_num;
    int scl_io_num;
    int clk_source;
    int glitch_ignore_cnt;
    int intr_priority;
    int trans_queue_depth;
    struct {
        uint32_t enable_internal_pullup : 1;
        uint32_t allow_pd : 1;
    } flags;
} i2c_master_bus_config_t;

typedef struct {
    int dev_addr_length;
    uint16_t device_address;
    int scl_speed_hz;
    int scl_wait_us;
    struct {
        uint32_t disable_ack_check : 1;
    } flags;
} i2c_device_config_t;

#define ESP_OK 0
#define ESP_ERR_INVALID_ARG 0x101

#define I2C_MASTER_WRITE 0
#define I2C_MASTER_READ 1

typedef uint32_t TickType_t;

#endif
