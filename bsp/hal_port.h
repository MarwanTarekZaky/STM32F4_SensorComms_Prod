
#ifndef HAL_PORT_H
#define HAL_PORT_H
#include <stdint.h>
#include <stddef.h>
int  hal_port_uart_tx(const uint8_t* data, size_t n);
void hal_port_uart_dma_rx_start(void (*on_rx_byte)(uint8_t b));
int  hal_port_i2c_read(uint8_t addr, uint8_t reg, uint8_t* buf, size_t n);
int  hal_port_i2c_write(uint8_t addr, uint8_t reg, const uint8_t* buf, size_t n);
int  hal_port_flash_erase(uint32_t off, uint32_t len);
int  hal_port_flash_program(uint32_t off, const uint8_t* data, uint32_t len);
uint32_t hal_port_time_ms(void);
#endif
