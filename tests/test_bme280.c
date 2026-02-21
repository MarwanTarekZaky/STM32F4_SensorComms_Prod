
#include "bme280.h"
#include <assert.h>
int main(){ bme280_calib_t c={.dig_T1=27504,.dig_T2=26435,.dig_T3=-1000,.dig_P1=36477,.dig_P2=-10685,.dig_P3=3024,.dig_P4=2855,.dig_P5=140,.dig_P6=-7,.dig_P7=15500,.dig_P8=-14600,.dig_P9=6000,.dig_H1=75,.dig_H2=362,.dig_H3=0,.dig_H4=334,.dig_H5=50,.dig_H6=30}; bme280_values_t v; bme280_compensate(&c,519888, 36477<<4, 35000, &v); assert(v.temperature_x100!=0); return 0; }
