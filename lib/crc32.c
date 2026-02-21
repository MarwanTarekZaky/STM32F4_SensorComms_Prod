
#include <stdint.h>
unsigned crc32(const void* d, unsigned n){ const uint8_t* p=d; uint32_t c=0xFFFFFFFF; for(unsigned i=0;i<n;i++){ c^=p[i]; for(int k=0;k<8;k++){ c=(c&1)?(c>>1)^0xEDB88320:(c>>1);} } return ~c; }
