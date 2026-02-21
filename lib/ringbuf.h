
#ifndef RINGBUF_H
#define RINGBUF_H
#include <stdint.h>
#include <stddef.h>

typedef struct { uint8_t* buf; size_t cap; size_t r; size_t w; size_t n; } ringbuf_t;
void rb_init(ringbuf_t* rb, uint8_t* mem, size_t cap);
size_t rb_write(ringbuf_t* rb, const void* data, size_t n);
size_t rb_read(ringbuf_t* rb, void* out, size_t n);
size_t rb_count(const ringbuf_t* rb);
size_t rb_space(const ringbuf_t* rb);
#endif
