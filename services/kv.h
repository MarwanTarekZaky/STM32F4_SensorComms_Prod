
#ifndef KV_H
#define KV_H
#include <stdint.h>
#include <stddef.h>
int kv_init(uint32_t base_off, uint32_t size);
int kv_set(const char* key, const uint8_t* val, size_t n);
int kv_get(const char* key, uint8_t* out, size_t m);
#endif
