#include "timer-micros.h"

static TIM_HandleTypeDef htim2 = {0};

void timer_init(void)
{
    __HAL_RCC_TIM2_CLK_ENABLE();
    htim2.Instance = TIM2;
    htim2.Init.Prescaler = APB1_FREQ_MHZ - 1;
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 0xFFFFFFFF;
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    /* 3. Инициализируем таймер через HAL */
    HAL_TIM_Base_Init(&htim2);
    HAL_TIM_Base_Init(&htim2);
    HAL_TIM_Base_Start(&htim2);
}

void timer_delay_us(uint32_t us)
{
    uint32_t time = timer_get_us();
    while (timer_get_us() - time < us);
}

uint32_t timer_get_us(void)
{
    return __HAL_TIM_GET_COUNTER(&htim2);
}
