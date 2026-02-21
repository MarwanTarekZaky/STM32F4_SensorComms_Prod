
#ifndef UART_DMA_H
#define UART_DMA_H
#include <stddef.h>
#include <stdint.h>
#include "ringbuf.h"
void uart_dma_init(void);
void uart_dma_on_rx_byte(uint8_t b);
size_t uart_dma_read(uint8_t* out, size_t n);
int uart_dma_write(const uint8_t* data, size_t n);
#endif
