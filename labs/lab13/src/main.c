#include "main.h"

static struct bmp3xx_desc bmp_handle;

// static void GPIO_Init(void)
// {
// 	GPIO_InitTypeDef GPIO_InitStruct = {0};
// 	LED_GPIO_CLK_EN();
// 	BUTTON_GPIO_CLK_EN();
	
// 	HAL_GPIO_WritePin(LED_PORT, LED_PIN, BUTTON_STATE_PRESSED);
// 	GPIO_InitStruct.Pin = LED_PIN;
// 	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
// 	GPIO_InitStruct.Pull = GPIO_NOPULL;
// 	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
// 	HAL_GPIO_Init(LED_PORT, &GPIO_InitStruct);
//     GPIO_InitStruct.Pin = BUTTON_PIN;
// 	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
// 	GPIO_InitStruct.Pull = GPIO_PULLDOWN;
// 	HAL_GPIO_Init(BUTTON_PORT, &GPIO_InitStruct);
// }

static void bmp_config(void)
{
    bmp_handle.read_register = i2c_wheels_read;
    bmp_handle.write_register = i2c_wheels_write;
    struct bmp3xx_cfg cfg = {
        .fifo.stop_on_full_en = 1,
        .fifo.time_en = 0,
        .fifo.press_en = 0,
        .fifo.temp_en = 0,
        .interrupt.drive = BMP3XX_INT_O_PP,
        .interrupt.level = BMP3XX_INT_LVL_ACTIVE_HIGH,
        .interrupt.latch_en = 0,
        .interrupt.fwtm_en = 0,
        .interrupt.ffull_en = 0,
        .interrupt.drdy_en = 0,
        .mode = BMP3XX_MODE_NORMAL,
        .press.en = 1,
        .press.ovs = BMP3XX_OVS_1X,
        .temp.en = 1,
        .temp.ovs = BMP3XX_OVS_1X,
        .iir_filt.en = 0,
        .iir_filt.coef = BMP3XX_IIR_FILT_COEF_1,
        .i2c_wdt.en = 0,
        .i2c_wdt.timeout = BMP3XX_I2C_WDT_1P25MS,
        .spi_mode = BMP3XX_SPI_MODE_SPI4,
        .read_register = i2c_wheels_read,
        .write_register = i2c_wheels_write,
    };
    bmp3xx_init(&bmp_handle, &cfg);
    bmp3xx_set_odr(&bmp_handle, BMP3XX_ODR_200HZ);
}

int main(void)
{
    MPU_Config();
	HAL_Init();
	SystemClock_Config();
    stdio_uart_init();
	i2c_wheels_init();
    i2c_wheels_set_i2c_device_address(BMP_SLAVE_ADDRESS);
    bmp_config();

    printf("Ready.\r\n");
    while (1)
    {
        bmp3xx_read_press_temp(&bmp_handle);
        bmp3xx_calc_temp(&bmp_handle);
        bmp3xx_calc_press(&bmp_handle);
        printf("Pressure: %f Pa; Temperature: %f ^oC\r\n", bmp_handle.press, bmp_handle.temp);
        HAL_Delay(1000);
    }
}
