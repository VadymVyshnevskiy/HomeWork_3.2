#ifndef MEASUREMENT_H
#define MEASUREMENT_H

#include "calibration.h"
#include <stdint.h>

typedef struct
{
    uint32_t raw;
    float manual_mv; /* RAW * 3300 / 4095 */
    float cali_mv;   /* RAW * real VDDA / 4095 */
    float error_pct; /* not meaningful when raw == 0 */
} measurement_t;

measurement_t measurement_take(const calibration_t *cal);

#endif
