
#include "ringbuf.h"
void rb_init(ringbuf_t* rb, uint8_t* mem, size_t cap){ rb->buf=mem; rb->cap=cap; rb->r=rb->w=rb->n=0; }
size_t rb_count(const ringbuf_t* rb){ return rb->n; }
size_t rb_space(const ringbuf_t* rb){ return rb->cap - rb->n; }
size_t rb_write(ringbuf_t* rb, const void* data, size_t n){ const uint8_t* p=data; size_t w=0; while(w<n && rb->n<rb->cap){ rb->buf[rb->w]=p[w++]; rb->w=(rb->w+1)%rb->cap; rb->n++; } return w; }
size_t rb_read(ringbuf_t* rb, void* out, size_t n){ uint8_t* p=out; size_t r=0; while(r<n && rb->n){ p[r++]=rb->buf[rb->r]; rb->r=(rb->r+1)%rb->cap; rb->n--; } return r; }
