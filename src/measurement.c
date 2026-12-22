#include "measurement.h"
#include "adc.h"
#include "config.h"

static float raw_to_mv(uint32_t raw, float vref_mv)
{
    return (float)raw * vref_mv / ADC_FULL_SCALE;
}

measurement_t measurement_take(const calibration_t *cal)
{
    measurement_t m = {0};
    m.raw = adc_read_avg(POT_CHANNEL);
    m.manual_mv = raw_to_mv(m.raw, VREF_NOMINAL_MV);
    m.cali_mv = raw_to_mv(m.raw, calibration_read_vdda_mv(cal));
    if (m.raw != 0U) /* cannot divide by 0 mV */
    {
        m.error_pct = (m.manual_mv - m.cali_mv) / m.cali_mv * 100.0f;
    }
    return m;
}
