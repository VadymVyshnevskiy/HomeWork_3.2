#ifndef ADC_H
#define ADC_H

#include <stdint.h>

/* ADC1, 12 bit, software start; also sets up the potentiometer pin */
void adc_init(void);

/* Average of ADC_OVERSAMPLING conversions of one channel */
uint32_t adc_read_avg(uint32_t channel);

#endif /* ADC_H */
