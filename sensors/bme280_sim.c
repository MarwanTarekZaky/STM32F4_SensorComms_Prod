
#include "bme280.h"
#include <stdint.h>
#include <stdlib.h>
void bme280_sim_sample(bme280_calib_t* c, int32_t* adc_T, int32_t* adc_P, int32_t* adc_H){
    (void)c; *adc_T = 519888; *adc_P = 36477<<4; *adc_H = 35000; }
