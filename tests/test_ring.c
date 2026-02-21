
#include "ringbuf.h"
#include <string.h>
#include <assert.h>
int main(){ uint8_t m[8]; ringbuf_t rb; rb_init(&rb,m,sizeof(m)); const char* s="abcd"; assert(rb_write(&rb,s,4)==4); char o[4]; assert(rb_read(&rb,o,4)==4); assert(memcmp(o,"abcd",4)==0); return 0; }
