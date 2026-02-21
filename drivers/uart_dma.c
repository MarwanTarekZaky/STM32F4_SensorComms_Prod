
#include "uart_dma.h"
#include "hal_port.h"
static ringbuf_t g_rx; static uint8_t g_mem[1024];
void uart_dma_init(void){ rb_init(&g_rx,g_mem,sizeof(g_mem)); hal_port_uart_dma_rx_start(uart_dma_on_rx_byte); }
void uart_dma_on_rx_byte(uint8_t b){ rb_write(&g_rx,&b,1); }
size_t uart_dma_read(uint8_t* out, size_t n){ return rb_read(&g_rx,out,n); }
int uart_dma_write(const uint8_t* data, size_t n){ return hal_port_uart_tx(data,n); }
