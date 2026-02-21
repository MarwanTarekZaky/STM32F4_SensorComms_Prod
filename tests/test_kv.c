
#include "kv.h"
#include <assert.h>
#include <string.h>
int main(){ assert(kv_init(0, 8192)==0); const char* k="foo"; const char* v="bar"; assert(kv_set(k,(const uint8_t*)v,3)==0); uint8_t out[8]; int r=kv_get(k,out,sizeof(out)); assert(r==3 && memcmp(out,"bar",3)==0); return 0; }
