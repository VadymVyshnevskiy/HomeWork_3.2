#ifndef TABLE_H
#define TABLE_H

#include "calibration.h"
#include "measurement.h"

void table_print_info(const calibration_t *cal);

void table_print_row(const measurement_t *m);

#endif
