
#include "i2c_bus.h"
#include "hal_port.h"
int i2c_read_reg(uint8_t addr, uint8_t reg, uint8_t* buf, size_t n){ return hal_port_i2c_read(addr,reg,buf,n); }
int i2c_write_reg(uint8_t addr, uint8_t reg, const uint8_t* buf, size_t n){ return hal_port_i2c_write(addr,reg,buf,n); }
