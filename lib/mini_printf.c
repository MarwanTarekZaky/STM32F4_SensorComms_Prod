
#include "mini_printf.h"
#include <stdarg.h>
#include <stdio.h>
int mini_snprintf(char* out, size_t m, const char* fmt, ...){ va_list ap; va_start(ap,fmt); int n=vsnprintf(out,m,fmt,ap); va_end(ap); return n; }
