
#include "bme280.h"
#include "i2c_bus.h"

static int16_t s16(int x){ return (int16_t)x; }
static uint16_t u16(int x){ return (uint16_t)x; }

int bme280_read_calib(uint8_t addr, bme280_calib_t* c){
    uint8_t b[26]; if(i2c_read_reg(addr,0x88,b,24)<0) return -1; c->dig_T1 = u16(b[1]<<8|b[0]); c->dig_T2 = s16(b[3]<<8|b[2]); c->dig_T3 = s16(b[5]<<8|b[4]); c->dig_P1 = u16(b[7]<<8|b[6]); c->dig_P2 = s16(b[9]<<8|b[8]); c->dig_P3 = s16(b[11]<<8|b[10]); c->dig_P4 = s16(b[13]<<8|b[12]); c->dig_P5 = s16(b[15]<<8|b[14]); c->dig_P6 = s16(b[17]<<8|b[16]); c->dig_P7 = s16(b[19]<<8|b[18]); c->dig_P8 = s16(b[21]<<8|b[20]); c->dig_P9 = s16(b[23]<<8|b[22]);
    uint8_t h1; if(i2c_read_reg(addr,0xA1,&h1,1)<0) return -1; c->dig_H1 = h1;
    uint8_t h[7]; if(i2c_read_reg(addr,0xE1,h,7)<0) return -1; c->dig_H2 = s16(h[1]<<8|h[0]); c->dig_H3 = h[2]; c->dig_H4 = (int16_t)((h[3]<<4)|(h[4]&0x0F)); c->dig_H5 = (int16_t)((h[5]<<4)|(h[4]>>4)); c->dig_H6 = (int8_t)h[6];
    c->t_fine=0; return 0;
}

void bme280_compensate(bme280_calib_t* c, int32_t adc_T, int32_t adc_P, int32_t adc_H, bme280_values_t* o){
    int32_t var1 = ((((adc_T>>3) - ((int32_t)c->dig_T1<<1))) * ((int32_t)c->dig_T2)) >> 11;
    int32_t var2 = (((((adc_T>>4) - ((int32_t)c->dig_T1)) * ((adc_T>>4) - ((int32_t)c->dig_T1))) >> 12) * ((int32_t)c->dig_T3)) >> 14;
    c->t_fine = var1 + var2; int32_t T = (c->t_fine * 5 + 128) >> 8; o->temperature_x100 = T;

    int64_t var1p = ((int64_t)c->t_fine) - 128000; int64_t var2p = var1p * var1p * (int64_t)c->dig_P6; var2p = var2p + ((var1p*(int64_t)c->dig_P5)<<17) + (((int64_t)c->dig_P4)<<35);
    var1p = ((var1p * var1p * (int64_t)c->dig_P3)>>8) + ((var1p * (int64_t)c->dig_P2)<<12); var1p = (((((int64_t)1)<<47)+var1p))*((int64_t)c->dig_P1)>>33;
    if(var1p==0){ o->pressure_pa=0; } else {
        int64_t p = 1048576 - adc_P; p = (((p<<31) - var2p)*3125)/var1p; int64_t v1=((int64_t)c->dig_P9 * (p>>13) * (p>>13))>>25; int64_t v2=((int64_t)c->dig_P8 * p)>>19; p = ((p + v1 + v2) >> 8) + (((int64_t)c->dig_P7)<<4); o->pressure_pa = (uint32_t)(p>>8);
    }

    int32_t v_x1_u32r = c->t_fine - 76800; v_x1_u32r = (((((adc_H<<14) - (((int32_t)c->dig_H4)<<20) - (((int32_t)c->dig_H5)*v_x1_u32r)) + 16384) >> 15) * (((((((v_x1_u32r * (int32_t)c->dig_H6) >> 10) * (((v_x1_u32r * (int32_t)c->dig_H3) >> 11) + 32768)) >> 10) + 2097152) * (int32_t)c->dig_H2 + 8192) >> 14));
    v_x1_u32r = v_x1_u32r - (((((v_x1_u32r >> 15) * (v_x1_u32r >> 15)) >> 7) * (int32_t)c->dig_H1) >> 4); if(v_x1_u32r < 0) v_x1_u32r=0; if(v_x1_u32r > 419430400) v_x1_u32r=419430400; o->humidity_x1024 = (uint32_t)(v_x1_u32r>>12);
}
