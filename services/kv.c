
#include "kv.h"
#include "tlv.h"
#include "hal_port.h"
#include <string.h>
static uint32_t g_base, g_size, g_w;
int kv_init(uint32_t base_off, uint32_t size){ g_base=base_off; g_size=size; g_w=0; return hal_port_flash_erase(g_base,g_size); }
int kv_set(const char* key, const uint8_t* val, size_t n){ uint8_t rec[4+64+4+1024]; size_t kl=strlen(key); if(kl>64||n>1024) return -1; int o=0; o+=tlv_put(rec+o,sizeof(rec)-o,0x1001,(const uint8_t*)key,kl); o+=tlv_put(rec+o,sizeof(rec)-o,0x1002,val,n); if(g_w+o>g_size) return -2; int r=hal_port_flash_program(g_base+g_w,rec,o); if(r==0) g_w+=o; return r; }
int kv_get(const char* key, uint8_t* out, size_t m){ uint32_t off=0; int found=-1; size_t fk=0, fv=0; const uint8_t* p; uint8_t buf[2048]; while(off<g_w){ uint16_t t; const uint8_t* v; size_t l; size_t pos=0; size_t rd= (g_w-off>sizeof(buf))? sizeof(buf): g_w-off; FILE* f=fopen("kv_flash.bin","rb"); if(!f) return -1; fseek(f,g_base+off,SEEK_SET); fread(buf,1,rd,f); fclose(f); while(tlv_get(buf,rd,pos,&t,&v,&l)==0){ if(t==0x1001){ fk=l; } else if(t==0x1002){ fv=l; if(fk && fv){ if(fk==strlen(key) && memcmp(v - (4+fk), key, fk)==0){ if(l>m) return -3; memcpy(out,v,l); found=(int)l; } fk=fv=0; } } pos++; } off += rd; }
 return found;
}
