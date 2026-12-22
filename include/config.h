#ifndef CONFIG_H
#define CONFIG_H

#include "stm32f4xx_hal.h"

/* ---------- pins ---------- */
#define POT_PORT GPIOA
#define POT_PIN GPIO_PIN_1 /* ADC1_IN1 */
#define POT_CHANNEL ADC_CHANNEL_1
#define UART_TX_PORT GPIOA
#define UART_TX_PIN GPIO_PIN_2 /* USART2_TX, AF7 */

/* ---------- UART ---------- */
#define UART_BAUDRATE 115200U

/* ---------- ADC ---------- */
#define ADC_FULL_SCALE 4095.0f  /* 12 bit */
#define VREF_NOMINAL_MV 3300.0f /* used by the manual formula */
#define ADC_OVERSAMPLING 16U
#define ADC_TIMEOUT_MS 10U

/* ---------- table ---------- */
#define SAMPLE_PERIOD_MS 100U
#define RAW_CHANGE_MIN 8 /* print a row only if RAW moved this much (~6 mV) */
#define HEADER_EVERY_ROWS 20U

#endif
