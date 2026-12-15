// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > strtok.c */
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libc/string/strtok.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define _impure_ptr D_001EBD70
#define strtok_r func_0010C558
#ifdef VERSION_F2   /* File 2's names for these */
#define D_001EBD70 _impure_ptr
#endif
#ifdef VERSION_F2   /* File 2's names for these */
#define func_0010C558 strtok_r
#endif
#include "libc/stdlib_3.h"
#include "libc/string_4.h"
#include "libc/reent_2.h"


// src: ICO sce/libc/string/strtok.c strtok
int strtok(int s, int sep) {
    return strtok_r(s, sep, (int)_impure_ptr + 0x5C);
}
