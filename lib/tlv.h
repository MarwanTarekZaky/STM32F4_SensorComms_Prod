
#ifndef TLV_H
#define TLV_H
#include <stdint.h>
#include <stddef.h>
int tlv_put(uint8_t* out, size_t m, uint16_t t, const uint8_t* v, size_t n);
int tlv_get(const uint8_t* in, size_t n, size_t idx, uint16_t* t, const uint8_t** v, size_t* len);
#endif
