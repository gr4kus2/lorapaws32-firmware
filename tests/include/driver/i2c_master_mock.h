#ifndef TEST_MOCKS_I2C_MASTER_H
#define TEST_MOCKS_I2C_MASTER_H

#include "driver/i2c_master.h"

namespace mock_i2c {
void reset_i2c_mock();
void set_read_reg_value(uint8_t value);
void set_read_reg_should_fail(bool fail);
}

#endif
