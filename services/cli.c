
#include "cli.h"
#include "uart_dma.h"
#include "kv.h"
#include "bme280.h"
#include "mini_printf.h"
#include <string.h>
static char inl[128]; static int ilen=0; static bme280_calib_t g_cal;
static void send(const char* s){ uart_dma_write((const uint8_t*)s, strlen(s)); }
void cli_init(void){ uart_dma_init(); kv_init(0, 64*1024); send("OK\r\n"); }
static void trim(char* s){ int n=strlen(s); while(n&& (s[n-1]=='\r'||s[n-1]=='\n'||s[n-1]==' ')) s[--n]=0; }
void cli_poll(void){ uint8_t b; while(uart_dma_read(&b,1)==1){ if(b=='\n'||b=='\r'){ inl[ilen]=0; trim(inl); if(ilen){ if(strncmp(inl,"ver",3)==0){ send("STM32F4 SensorComms\r\n"); }
        else if(strncmp(inl,"kv set ",7)==0){ const char* p=inl+7; const char* sp=strchr(p,' '); if(sp){ char key[64]; memcpy(key,p,sp-p); key[sp-p]=0; uint8_t val[512]; size_t vl=strlen(sp+1); memcpy(val,sp+1,vl); int r=kv_set(key,val,vl); char buf[64]; mini_snprintf(buf,sizeof(buf),"KV %d\r\n",r); send(buf);} }
        else if(strncmp(inl,"kv get ",7)==0){ const char* k=inl+7; uint8_t out[512]; int r=kv_get(k,out,sizeof(out)); if(r>0){ uart_dma_write(out,r); send("\r\n"); } else { send("ERR\r\n"); } }
        else if(strncmp(inl,"bme sample",10)==0){ int32_t t,p,h; (void)t;(void)p;(void)h; int32_t adc_T,adc_P,adc_H; bme280_values_t v; bme280_compensate(&g_cal, 519888, 36477<<4, 35000, &v); char buf[96]; mini_snprintf(buf,sizeof(buf),"T=%ld.%02ldC P=%lu Pa H=%lu/1024\r\n", (long)(v.temperature_x100/100),(long)(v.temperature_x100%100),(unsigned long)v.pressure_pa,(unsigned long)v.humidity_x1024); send(buf);} 
        else { send("?\r\n"); } }
        ilen=0; }
      else if(ilen< (int)sizeof(inl)-1){ inl[ilen++]=(char)b; } }
}
