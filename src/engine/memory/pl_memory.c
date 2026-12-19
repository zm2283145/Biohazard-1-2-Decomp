/* BOTH GAMES | engine > memory > pl_memory.c */
/* Small Capcom library helpers: plReport (a debug print), plMemset and plMemmove. */
#include "common.h"
#include "capcom/ee_stdarg.h"

extern char plReportMessage[];

s32 vsprintf(char *buf, const char *fmt, va_list ap);

/* plReport: Capcom's shared library, report.
   Formats a message into plReportMessage and prints nothing; returns 1. The lobby's picture loaders send it their
   error messages.
   Both games. */
// src: MH2 0x001832E0
// src: MH1 0x00193EF0
s32 plReport(const char *fmt, ...) {
    va_list args;

    va_start(args, fmt);
    vsprintf(plReportMessage, fmt, args);
    return 1;
}

/* plMemset: Capcom's shared library, memset.
   Fills size bytes with a value.
   Both games. */
void plMemset(void *p, u8 value, s32 size) {
    u8 *dst = p;
    s32 i;

    for (i = 0; i < size; i++) {
        *dst++ = value;
    }
}

/* plMemmove: Capcom's shared library, memmove.
   Copies size bytes from src to dst, safely when they overlap (the heap's own memmove): backwards when dst lies inside
   the source. match: the empty `if` on each byte read keeps the source pointer's old value in a register of its own
   before every step, as in the game; the test of the byte compiles to nothing.
   Both games. */
// src: MH2 0x001833E0
void plMemmove(void *dst, void *src, s32 size) {
    s32 i;
    s8 *dstByte = dst;
    s8 *srcByte = src;
    s8 byte;

    if (srcByte < dstByte && dstByte < srcByte + size) {
        dstByte += size - 1;
        srcByte += size - 1;
        for (i = 0; i < size; i++) {
            if (byte = *srcByte--) {
            }
            *dstByte-- = byte;
        }
    } else {
        for (i = 0; i < size; i++) {
            if (byte = *srcByte++) {
            }
            *dstByte++ = byte;
        }
    }
}
