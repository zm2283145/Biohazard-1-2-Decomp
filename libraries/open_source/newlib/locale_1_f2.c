// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > locale_1_f2.c */
/* The C library (newlib): setlocale.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libc/locale/locale.c. */
#define setlocale func_00106AB8
#include "libc/reent_2.h"

char *_setlocale_r(struct Reent *data, int category, const char *locale);

/* Sets or asks for the language settings: _setlocale_r with the library's own data. */
// src: ICO sce/libc/locale/locale.c setlocale
char *setlocale(int category, const char *locale) {
    return _setlocale_r(_impure_ptr, category, locale);
}
