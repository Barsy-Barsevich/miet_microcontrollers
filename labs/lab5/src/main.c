#include "main.h"

static TIM_HandleTypeDef        htim2;

static void IC_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    TIM_IC_InitTypeDef sConfigIC;

    __HAL_RCC_TIM2_CLK_ENABLE();
    BUTTON_GPIO_CLK_EN();

    GPIO_InitStruct.Pin = BUTTON_PIN;
    GPIO_InitStruct.Mode  = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = BUTTON_PULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF1_TIM2;
	HAL_GPIO_Init(BUTTON_PORT, &GPIO_InitStruct);

    htim2.Instance = TIM2;
    htim2.Init.Prescaler = 280 - 1;
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 0xFFFFFFFF;
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    HAL_TIM_IC_Init(&htim2);

    sConfigIC.ICPolarity = TIM_IC_POLARITY;
    sConfigIC.ICSelection = TIM_ICSELECTION_DIRECTTI;
    sConfigIC.ICPrescaler = TIM_ICPSC_DIV1;
    sConfigIC.ICFilter = 0x0;
    HAL_TIM_IC_ConfigChannel(&htim2, &sConfigIC, TIM_CHANNEL_1);
    HAL_TIM_IC_Start(&htim2, TIM_CHANNEL_1);
}

int main(void)
{
    MPU_Config();
	HAL_Init();
	SystemClock_Config();
	IC_Init();
    stdio_uart_init();

    while (1)
    {
        uint32_t pressure_time_us = HAL_TIM_ReadCapturedValue(&htim2, TIM_CHANNEL_1);
        uint32_t time_us = __HAL_TIM_GET_COUNTER(&htim2);
        uint32_t time_from_pressure_us = time_us - pressure_time_us;
        float time_from_pressure = (float)time_from_pressure_us * 0.000001F;
        printf("Last button pressure was %.02f seconds ago.\r\n", time_from_pressure);
        HAL_Delay(1000);
    }
}
