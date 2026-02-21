
#include "tlv.h"
int tlv_put(uint8_t* out, size_t m, uint16_t t, const uint8_t* v, size_t n){ if(m<4+n) return -1; out[0]=(uint8_t)(t>>8); out[1]=(uint8_t)t; out[2]=(uint8_t)(n>>8); out[3]=(uint8_t)n; for(size_t i=0;i<n;i++) out[4+i]=v[i]; return (int)(4+n); }
int tlv_get(const uint8_t* in, size_t n, size_t idx, uint16_t* t, const uint8_t** v, size_t* len){ size_t i=0; size_t j=0; while(i+4<=n){ uint16_t tt=(in[i]<<8)|in[i+1]; size_t l=(in[i+2]<<8)|in[i+3]; i+=4; if(i+l>n) return -1; if(j==idx){ *t=tt; *v=in+i; *len=l; return 0; } i+=l; j++; } return -1; }
