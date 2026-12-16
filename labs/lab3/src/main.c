#include "main.h"

GPIO_TypeDef *led_ports[3] = {LED_1_PORT, LED_2_PORT, LED_3_PORT};
uint16_t led_pins[3] = {LED_1_PIN, LED_2_PIN, LED_3_PIN};
GPIO_TypeDef *button_ports[3] = {BUTTON_1_PORT, BUTTON_2_PORT, BUTTON_3_PORT};
uint16_t button_pins[3] = {BUTTON_1_PIN, BUTTON_2_PIN, BUTTON_3_PIN};

static void GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	LED_1_GPIO_CLK_EN();
	LED_2_GPIO_CLK_EN();
	LED_3_GPIO_CLK_EN();
	BUTTON_1_GPIO_CLK_EN();
	BUTTON_2_GPIO_CLK_EN();
	BUTTON_3_GPIO_CLK_EN();
	
    for (unsigned i=0; i<3; i++)
    {
        HAL_GPIO_WritePin(led_ports[i], led_pins[i], GPIO_PIN_RESET);
    }
	GPIO_InitStruct.Pin = LED_1_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	HAL_GPIO_Init(LED_1_PORT, &GPIO_InitStruct);
	GPIO_InitStruct.Pin = LED_2_PIN;
	HAL_GPIO_Init(LED_2_PORT, &GPIO_InitStruct);
	GPIO_InitStruct.Pin = LED_3_PIN;
	HAL_GPIO_Init(LED_3_PORT, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = BUTTON_1_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = BUTTON_1_PULL;
	HAL_GPIO_Init(BUTTON_1_PORT, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = BUTTON_2_PIN;
	GPIO_InitStruct.Pull = BUTTON_2_PULL;
	HAL_GPIO_Init(BUTTON_2_PORT, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = BUTTON_3_PIN;
	GPIO_InitStruct.Pull = BUTTON_3_PULL;
	HAL_GPIO_Init(BUTTON_3_PORT, &GPIO_InitStruct);
}

int main(void)
{
    MPU_Config();
	HAL_Init();
	SystemClock_Config();
	GPIO_Init();

    GPIO_PinState button_previous_state[3] = {BUTTON_1_STATE_RELEASED, BUTTON_2_STATE_RELEASED, BUTTON_3_STATE_RELEASED};
    uint32_t time = HAL_GetTick();
    uint32_t button_change_time[3] = {time, time, time};
    bool button_has_been_proceeded[3] = {false, false, false};
	while (1)
	{
        for (unsigned i=0; i<3; i++)
        {
            GPIO_PinState state = HAL_GPIO_ReadPin(button_ports[i], button_pins[i]);
            if (state != button_previous_state[i])
            {
                button_change_time[i] = HAL_GetTick();
                button_has_been_proceeded[i] = false;
            }
            else if (!button_has_been_proceeded[i])
            {
                if (HAL_GetTick() - button_change_time[i] > BUTTON_BOUNCE_PROTECT_TIME_MS)
                {
                    HAL_GPIO_WritePin(led_ports[i], led_pins[i], state);
                    button_has_been_proceeded[i] = true;
                }
            }
            button_previous_state[i] = state;
        }
	}
}
