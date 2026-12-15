// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > kprintf2_0_scePrintf.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/kprintf2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl.h"

typedef char *va_list;

#define va_start(ap, last) ((ap) = (char *)__builtin_next_arg(last) - (8 - __builtin_args_info(0)) * 8)

extern void (*putchar_hook)(int c);

void deci2Putchar(int c);

void kvprintf(const char *fmt, va_list ap);

// src: DW4 src/sony/libkernl/kprintf2.c scePrintf
void scePrintf(const char *format, ...)  {
    void (*saved)(int c) = putchar_hook;
    va_list ap;

    putchar_hook = deci2Putchar;
    va_start(ap, format);
    kvprintf(format, ap);
    putchar_hook = saved;
}
