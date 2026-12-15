// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > r_mem.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_mem.c). The memory functions of RCOM: R_malloc,
   R_realloc, R_free and their locked forms, and the functions an application installs behind them (R_mem_ctrl,
   R_set/get[_locked]_mem_functions). */

/* the donor headers' and sources' names for these */
#define free_locked_func D_00718688
#define malloc_locked_func D_00718684
#include "rcom/r_com.h"
#include <stdlib.h>

extern R_MallocFunc malloc_locked_func;

extern R_FreeFunc free_locked_func;

/* The mode and the five hooks, which start as the functions of the C library. */
// src: OPENBN ref/rcom-1.1.0/r_mem.c R_set_locked_mem_functions
void R_set_locked_mem_functions(R_MallocFunc m, R_FreeFunc f) {
    if (m == 0 || f == 0) {
        return;
    }
    malloc_locked_func = m;
    free_locked_func = f;
}
