
#include "hal_port.h"
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

static void (*g_rx)(uint8_t)=0;

int hal_port_uart_tx(const uint8_t* data, size_t n){
    return (int)fwrite(data,1,n,stdout);
}

void hal_port_uart_dma_rx_start(void (*on_rx_byte)(uint8_t b)){
    g_rx = on_rx_byte;
    (void)g_rx;
}

int hal_port_i2c_read(uint8_t addr, uint8_t reg, uint8_t* buf, size_t n){
    (void)addr; (void)reg; for(size_t i=0;i<n;i++) buf[i]=0; return (int)n;
}

int hal_port_i2c_write(uint8_t addr, uint8_t reg, const uint8_t* buf, size_t n){
    (void)addr; (void)reg; (void)buf; return (int)n;
}

int hal_port_flash_erase(uint32_t off, uint32_t len){
    FILE* f = fopen("kv_flash.bin","r+b"); if(!f) f=fopen("kv_flash.bin","w+b");
    if(!f) return -1; fseek(f,0,SEEK_END); long sz=ftell(f); if(sz < (long)(off+len)){ size_t need=(off+len)-sz; fseek(f,0,SEEK_END); for(size_t i=0;i<need;i++) fputc(0xFF,f);} 
    fseek(f,off,SEEK_SET); for(uint32_t i=0;i<len;i++) fputc(0xFF,f); fclose(f); return 0;
}

int hal_port_flash_program(uint32_t off, const uint8_t* data, uint32_t len){
    FILE* f = fopen("kv_flash.bin","r+b"); if(!f) f=fopen("kv_flash.bin","w+b"); if(!f) return -1;
    fseek(f,off,SEEK_SET); fwrite(data,1,len,f); fclose(f); return 0;
}

uint32_t hal_port_time_ms(void){
    struct timespec ts; clock_gettime(CLOCK_REALTIME,&ts);
    return (uint32_t)(ts.tv_sec*1000ull + ts.tv_nsec/1000000ull);
}
