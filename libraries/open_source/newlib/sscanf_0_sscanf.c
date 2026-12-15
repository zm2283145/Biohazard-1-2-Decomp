// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > sscanf_0_sscanf.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/sscanf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "libc/newlib_stdio.h"
#include "cri/string_2.h"

int eofread(void *cookie, char *buf, int len);

int eofread(void *cookie, char *buf, int len);


// src: DW4 src/newlib/sscanf.c sscanf
int sscanf(const char *str, const char *fmt, ...) {
    int ret;
    va_list ap;
    FILE f;

    f._flags = __SRD;
    f._bf._base = f._p = (unsigned char *)str;
    f._bf._size = f._r = strlen(str);
    f._read = eofread;
    f._ub._base = 0;
    f._lb._base = 0;
    f._data = _REENT;
    va_start(ap, fmt);
    ret = __svfscanf(&f, fmt, ap);
    va_end(ap);
    return ret;
}
