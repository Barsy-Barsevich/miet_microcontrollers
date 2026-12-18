#include "i2c_wheels.h"

static I2C_HandleTypeDef hi2c;
static uint8_t device_address = 0;

void i2c_wheels_init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

    // PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_I2C4;
    // PeriphClkInitStruct.I2c123ClockSelection = RCC_I2C123CLKSOURCE_D2PCLK1;
    // HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct);
    // __HAL_RCC_GPIOD_CLK_ENABLE();
    // __HAL_RCC_I2C4_CLK_ENABLE();
    // GPIO_InitStruct.Pin = GPIO_PIN_12 | GPIO_PIN_13;
    // GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    // GPIO_InitStruct.Pull = GPIO_PULLUP;
    // GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    // GPIO_InitStruct.Alternate = GPIO_AF4_I2C4;
    // HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_I2C1;
    PeriphClkInitStruct.I2c123ClockSelection = RCC_I2C123CLKSOURCE_D2PCLK1;
    HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct);
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_I2C1_CLK_ENABLE();
    GPIO_InitStruct.Pin = GPIO_PIN_6 | GPIO_PIN_7;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF4_I2C1;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    hi2c.Instance = I2C1;
    hi2c.Init.Timing = 0x10C0ECFF;
    hi2c.Init.OwnAddress1 = 0;
    hi2c.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    hi2c.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
    hi2c.Init.OwnAddress2 = 0;
    hi2c.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
    hi2c.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
    hi2c.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
    HAL_I2C_Init(&hi2c);
}

void i2c_wheels_set_i2c_device_address(uint8_t address)
{
    device_address = address;
}

int i2c_wheels_read(uint8_t address, uint8_t *value, unsigned len)
{
    HAL_StatusTypeDef status;
    status = HAL_I2C_Mem_Read
    (
        &hi2c, 
        device_address, 
        address, 
        I2C_MEMADD_SIZE_8BIT, 
        value, 
        len,
        HAL_MAX_DELAY
    );
    return status == HAL_OK ? 0 : -1;
}

int i2c_wheels_write(uint8_t address, const uint8_t *value, unsigned len)
{
    HAL_StatusTypeDef status;
    status = HAL_I2C_Mem_Write
    (
        &hi2c, 
        device_address, 
        address, 
        I2C_MEMADD_SIZE_8BIT, 
        value, 
        len,
        HAL_MAX_DELAY
    );
    return status == HAL_OK ? 0 : -1;
}