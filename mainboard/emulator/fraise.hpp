#pragma once

#define FRAISE_ID 0

void fraise_printf(const char* fmt, ...) __attribute__ ((format (printf, 1, 2)));
uint8_t gethexbyte(const char *buf);

