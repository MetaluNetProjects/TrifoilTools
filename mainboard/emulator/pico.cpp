// pico emulation
// 2026 Antoine Rousseau

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/time.h>
#include <cstring>
#include <stdarg.h>

#include "pico.h"
#include "fraise.hpp"
#include "fraise_bus.hpp"

absolute_time_t make_timeout_time_ms(int ms) {
    struct timeval tv;
    struct timeval tv_offset {
        .tv_sec = ms / 1000, .tv_usec = (ms % 1000) * 1000
    };
    gettimeofday(&tv, 0);
    timeradd(&tv, &tv_offset, &tv);
    return tv;
}

bool time_reached(absolute_time_t t) {
    struct timeval tv;
    gettimeofday(&tv, 0);
    return timercmp(&t, &tv, < );
}

absolute_time_t at_the_end_of_time { .tv_sec = (long)1e12, .tv_usec = 0};

absolute_time_t get_absolute_time() {
    struct timeval tv;
    gettimeofday(&tv, 0);
    return tv;
}

absolute_time_t boot_time = get_absolute_time();

uint32_t to_ms_since_boot (absolute_time_t t) {
    struct timeval tv;
    timersub(&t, &boot_time, &tv);
    return tv.tv_sec * 1000U + tv.tv_usec / 1000U;
}

int64_t absolute_time_diff_us (absolute_time_t from, absolute_time_t to) {
    struct timeval tv;
    timersub(&to, &from, &tv);
    return tv.tv_sec * 1000000U + tv.tv_usec;
}

// ---------------------------------------------- //

uint8_t fraise_get_uint8() {
    return 0;
}

FraiseBus *fraise_main_bus() {
    static FraiseBus bus;
    return &bus;
}

uint8_t gethexbyte(const char *buf)
{
    uint8_t cl, ch;
    ch = buf[0] - '0';
    if(ch > 9) ch += '9' - 'A' + 1;
    cl = buf[1] - '0';
    if(cl > 9) cl += '9' - 'A' + 1;
    return (ch << 4) + cl;
}

void fraise_printf(const char* fmt, ...) {
    va_list args;
    char buf[MAXPDSTRING];
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    t_binbuf *bb = binbuf_new();
    binbuf_text(bb, buf, strlen(buf));
    outlet_anything(fraise_main_bus()->get_outlet(), gensym("fraise"), binbuf_getnatom(bb), binbuf_getvec(bb));
    binbuf_free(bb);
}


