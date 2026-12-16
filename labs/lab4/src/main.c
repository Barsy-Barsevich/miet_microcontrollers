#include "main.h"

static void GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	LED_GPIO_CLK_EN();
	
	HAL_GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_RESET);
	GPIO_InitStruct.Pin = LED_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	HAL_GPIO_Init(LED_PORT, &GPIO_InitStruct);
}

int main(void)
{
    MPU_Config();
	HAL_Init();
	SystemClock_Config();
	GPIO_Init();
    timer_init();

	while (1)
	{
		HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
        timer_delay_us(500000UL);
	}
}
