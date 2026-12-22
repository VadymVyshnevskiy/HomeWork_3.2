#ifndef CALIBRATION_H
#define CALIBRATION_H

#include <stdbool.h>
#include <stdint.h>

typedef struct
{
    uint32_t vrefint_cal; /* VREFINT raw value measured at the factory at 3.3 V */
    bool factory;         /* false: no valid factory data, typical value is used */
} calibration_t;

calibration_t calibration_load(void);

float calibration_read_vdda_mv(const calibration_t *cal);

#endif
