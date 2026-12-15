#include "main.h"

uint32_t periods[] = {PERIODE_0_MS, PERIODE_1_MS, PERIODE_2_MS};
uint32_t periode_state = 0;

static void GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	LED_GPIO_CLK_EN();
	BUTTON_GPIO_CLK_EN();
	
	HAL_GPIO_WritePin(LED_PORT, LED_PIN, BUTTON_STATE_PRESSED);
	GPIO_InitStruct.Pin = LED_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	HAL_GPIO_Init(LED_PORT, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = BUTTON_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLDOWN;
	HAL_GPIO_Init(BUTTON_PORT, &GPIO_InitStruct);
}

int main(void)
{
    MPU_Config();
	HAL_Init();
	SystemClock_Config();
	GPIO_Init();

    uint32_t previous_time = HAL_GetTick();
    GPIO_PinState button_previous_state = BUTTON_STATE_RELEASED;
    uint32_t button_pressure_time = 0;
    bool button_has_been_pressed = false;
	while (1)
	{
        GPIO_PinState state = HAL_GPIO_ReadPin(BUTTON_PORT, BUTTON_PIN);
        if (state == BUTTON_STATE_PRESSED)
        {
            if (button_previous_state == BUTTON_STATE_RELEASED)
            {
                button_pressure_time = HAL_GetTick();
                button_has_been_pressed = true;
            }
            else if (button_has_been_pressed)
            {
                if (HAL_GetTick() - button_pressure_time > BUTTON_BOUNCE_PROTECT_TIME_MS)
                {
                    periode_state += 1;
                    if (periode_state >= 3)
                    {
                        periode_state = 0;
                    }
                    button_has_been_pressed = false;
                    // HAL_GPIO_WritePin(LED_PORT, LED_PIN, );
                }
            }
        }
        button_previous_state = state;

        uint32_t time = HAL_GetTick();
        if (time - previous_time >= periods[periode_state])
        {
		    HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
            previous_time = time;
        }
	}
}
