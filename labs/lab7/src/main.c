#include "main.h"

static TIM_HandleTypeDef        htim2;

static void PWM_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
    __HAL_RCC_TIM2_CLK_ENABLE();
    LED_GPIO_CLK_EN();

    GPIO_InitStruct.Pin = LED_PIN;
    GPIO_InitStruct.Mode  = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF1_TIM2;
	HAL_GPIO_Init(LED_PORT, &GPIO_InitStruct);

    htim2.Instance = TIM2;
    htim2.Init.Prescaler = 280 - 1;
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = TIMER_PERIODE_US;
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    HAL_TIM_PWM_Init(&htim2);

    TIM_OC_InitTypeDef sConfigOC = {0};
    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = OCR_BOTTOM_BORDER_US;
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_ENABLE;
    HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
}

int main(void)
{
    MPU_Config();
	HAL_Init();
	SystemClock_Config();
	PWM_Init();

    while (1)
    {
        double time_s = (double)HAL_GetTick() / 1000;
        double factor = sin(2 * M_PI * time_s / BRIGHT_CHANGE_PERIODE_S) * 0.5 + 0.5;
        uint32_t ocr = (uint32_t)((double)(TIMER_PERIODE_US-OCR_BOTTOM_BORDER_US-OCR_TOP_BORDER_US) * factor);
        ocr += OCR_BOTTOM_BORDER_US;
        __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, ocr);
    }
}
