#include "table.h"
#include "config.h"
#include <stdio.h>

static void print_header(void)
{
    printf("\r\n RAW   U_manual(mV)   U_cali(mV)   Error(%%)\r\n");
    printf("--------------------------------------------\r\n");
}

void table_print_info(const calibration_t *cal)
{
    printf("\r\nADC calibration - STM32F411CE, ADC1_IN1 (PA1)\r\n");
    printf("Resolution  : 12 bit (0..4095)\r\n");
    printf("Attenuation : none, input range 0..VDDA\r\n");
    printf("Vref        : nominal %.0f mV, measured %.0f mV\r\n",
           (double)VREF_NOMINAL_MV, (double)calibration_read_vdda_mv(cal));
    printf("Calibration : VREFINT_CAL = %lu (%s)\r\n", (unsigned long)cal->vrefint_cal,
           cal->factory ? "factory" : "typical, NO factory data!");
}

void table_print_row(const measurement_t *m)
{
    static uint32_t rows = 0;

    if (rows++ % HEADER_EVERY_ROWS == 0U)
    {
        print_header();
    }

    printf("%4lu   %12.1f   %10.1f   ", (unsigned long)m->raw,
           (double)m->manual_mv, (double)m->cali_mv);
    if (m->raw == 0U)
    {
        printf("%8s\r\n", "-");
    }
    else
    {
        printf("%8.2f\r\n", (double)m->error_pct);
    }
}
