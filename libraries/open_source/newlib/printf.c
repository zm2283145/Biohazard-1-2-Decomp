// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > printf.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/printf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "libc/newlib_stdio.h"


// src: DW4 src/newlib/printf.c _printf_r
int _printf_r(struct _reent *ptr, const char *fmt, ...) {
    va_list ap;
    int ret;

    va_start(ap, fmt);
    ret = _vfprintf_r(ptr, ptr->_stdout, fmt, ap);
    va_end(ap);
    return ret;
}


// src: DW4 src/newlib/printf.c printf
int printf(const char *fmt, ...) {
    va_list ap;
    int ret;

    _REENT->_stdout->_data = _REENT;
    va_start(ap, fmt);
    ret = vfprintf(_REENT->_stdout, fmt, ap);
    va_end(ap);
    return ret;
}
