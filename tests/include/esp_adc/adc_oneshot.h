#ifndef TEST_MOCKS_ADC_ONESHOOT_H
#define TEST_MOCKS_ADC_ONESHOOT_H

#include <stdint.h>

typedef int adc_unit_t;
typedef int adc_channel_t;
typedef void* adc_oneshot_unit_handle_t;
typedef void* adc_oneshot_chan_handle_t;

#define ADC_UNIT_1 1
#define ADC_UNIT_2 2
#define ADC_BITWIDTH_12 12
#define ADC_ATTEN_DB_12 3
#define ADC_CHANNEL_0 0

#define ESP_OK 0
#define ESP_ERR_INVALID_ARG 0x101
#define ESP_ERR_INVALID_STATE 0x102

typedef struct {
    int unit_id;
} adc_oneshot_unit_init_cfg_t;

typedef struct {
    int bitwidth;
    int atten;
} adc_oneshot_chan_cfg_t;

#endif
