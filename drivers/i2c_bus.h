
#ifndef I2C_BUS_H
#define I2C_BUS_H
#include <stdint.h>
#include <stddef.h>
int i2c_read_reg(uint8_t addr, uint8_t reg, uint8_t* buf, size_t n);
int i2c_write_reg(uint8_t addr, uint8_t reg, const uint8_t* buf, size_t n);
#endif
