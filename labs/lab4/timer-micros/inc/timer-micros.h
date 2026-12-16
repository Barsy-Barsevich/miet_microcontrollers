#pragma once

#include <stdint.h>
#include "stm32h7xx_hal.h"

void timer_init(void);
void timer_delay_us(uint32_t us);
uint32_t timer_get_us(void);
