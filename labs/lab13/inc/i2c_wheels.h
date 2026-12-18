#pragma once

#include <stdint.h>
#include "stm32h7xx_hal.h"

void i2c_wheels_init(void);
void i2c_wheels_set_i2c_device_address(uint8_t address);
int i2c_wheels_read(uint8_t address, uint8_t *value, unsigned len);
int i2c_wheels_write(uint8_t address, const uint8_t *value, unsigned len);
