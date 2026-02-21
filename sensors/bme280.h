
#ifndef BME280_H
#define BME280_H
#include <stdint.h>
#include <stddef.h>

typedef struct { uint16_t dig_T1; int16_t dig_T2; int16_t dig_T3; uint16_t dig_P1; int16_t dig_P2; int16_t dig_P3; int16_t dig_P4; int16_t dig_P5; int16_t dig_P6; int16_t dig_P7; int16_t dig_P8; int16_t dig_P9; uint8_t dig_H1; int16_t dig_H2; uint8_t dig_H3; int16_t dig_H4; int16_t dig_H5; int8_t dig_H6; int32_t t_fine; } bme280_calib_t;

typedef struct { int32_t temperature_x100; uint32_t pressure_pa; uint32_t humidity_x1024; } bme280_values_t;

int bme280_read_calib(uint8_t addr, bme280_calib_t* c);
void bme280_compensate(bme280_calib_t* c, int32_t adc_T, int32_t adc_P, int32_t adc_H, bme280_values_t* out);
#endif
