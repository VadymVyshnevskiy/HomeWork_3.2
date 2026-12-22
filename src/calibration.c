#include "calibration.h"
#include "adc.h"
#include "config.h"
#include "error_handler.h"
#include "stm32f4xx_ll_adc.h" /* VREFINT_CAL_ADDR, VREFINT_CAL_VREF */

/* VREFINT is 1.18..1.24 V, so a valid factory value is about 1464..1539 */
#define VREFINT_CAL_MIN 1400U
#define VREFINT_CAL_MAX 1600U
#define VREFINT_CAL_TYPICAL 1502U /* 1.21 V at 3.3 V, 12 bit */

calibration_t calibration_load(void)
{
    calibration_t cal;
    cal.vrefint_cal = *VREFINT_CAL_ADDR;
    cal.factory = cal.vrefint_cal >= VREFINT_CAL_MIN && cal.vrefint_cal <= VREFINT_CAL_MAX;
    if (!cal.factory)
    {
        cal.vrefint_cal = VREFINT_CAL_TYPICAL;
    }
    return cal;
}

float calibration_read_vdda_mv(const calibration_t *cal)
{
    uint32_t vrefint_raw = adc_read_avg(ADC_CHANNEL_VREFINT);
    if (vrefint_raw == 0U)
    {
        Error_Handler();
    }
    return (float)VREFINT_CAL_VREF * (float)cal->vrefint_cal / (float)vrefint_raw;
}
