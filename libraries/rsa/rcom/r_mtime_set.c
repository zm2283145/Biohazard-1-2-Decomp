// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > r_mtime_set.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_mtime_set.c).
   R_mtime_set: installs R_mtime as the time source. */

#include "rcom/r_com.h"
#include <string.h>
#include "rcom/time_mi_2.h"

/*
 * R_mtime and R_mtime_set.
 */
// src: OPENBN ref/rcom-1.1.0/r_mtime_set.c R_mtime_set
int R_mtime_set(void) {
    R_time_set_func(R_mtime);
    return 0;
}
