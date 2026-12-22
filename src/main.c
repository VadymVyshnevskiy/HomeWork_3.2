#include "adc.h"
#include "calibration.h"
#include "config.h"
#include "error_handler.h"
#include "measurement.h"
#include "table.h"
#include "uart.h"
#include <stdbool.h>
#include <stdlib.h>

int main(void)
{
    HAL_Init();
    uart_init();
    adc_init();

    calibration_t cal = calibration_load();
    table_print_info(&cal);

    uint32_t last_ms = HAL_GetTick();
    bool first = true;
    int32_t printed_raw = 0;

    while (1)
    {
        if (HAL_GetTick() - last_ms >= SAMPLE_PERIOD_MS)
        {
            last_ms += SAMPLE_PERIOD_MS;

            measurement_t m = measurement_take(&cal);
            if (first || abs((int)m.raw - (int)printed_raw) >= RAW_CHANGE_MIN)
            {
                first = false;
                printed_raw = (int32_t)m.raw;
                table_print_row(&m);
            }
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
