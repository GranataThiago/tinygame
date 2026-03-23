#include "tinygame/tg_logger.h"
#include <stdarg.h>
#include <stdio.h>

void tg_log(const char* fmt, ...) {
    va_list args;
    printf("[TinyGame] ");
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
}