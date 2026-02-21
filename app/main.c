
#include "cli.h"
#include "hal_port.h"
#include <stdint.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif
int main(){ cli_init(); for(;;){ cli_poll(); #ifdef _WIN32 Sleep(1); #else usleep(1000); #endif } }
