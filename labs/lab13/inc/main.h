#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "stm32h7xx_hal.h"

#include "clock_config.h"
#include "mpu_config.h"
#include "stdio_uart.h"
#include "bmp3xx_barsotion.h"
#include "bmp3xx_barsotion_const.h"

#include "i2c_wheels.h"

int main(void);
