// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > locale_f2.c */
/* The C library (newlib): finding an environment variable.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libc/locale/locale.c. */
#define _findenv func_00106860
#include "libc/reent_2.h"

char *_findenv_r(struct Reent *data, const char *name, int *offset);

/* The value of an environment variable, and its place in the list in offset; 0 when there is none. _findenv_r with
   the library's own data. */
// src: ICO sce/libc/locale/locale.c setlocale
char *_findenv(const char *name, int *offset) {
    return _findenv_r(_impure_ptr, name, offset);
}
