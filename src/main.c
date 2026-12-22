#include "adc.h"
#include "calibration.h"
#include "config.h"
#include "error_handler.h"
#include "measurement.h"
#include "table.h"
#include "uart.h"

int main(void)
{
    HAL_Init();
    uart_init();
    adc_init();

    calibration_t cal = calibration_load();
    table_print_info(&cal);

    uint32_t last_ms = HAL_GetTick();

    while (1)
    {
        if (HAL_GetTick() - last_ms >= SAMPLE_PERIOD_MS)
        {
            last_ms += SAMPLE_PERIOD_MS;

            measurement_t m = measurement_take(&cal);
            table_print_row(&m);
        }
    }
}

void SysTick_Handler(void)
{
    HAL_IncTick();
}

void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}
