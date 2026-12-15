// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > r_mtime.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_mtime.c). R_mtime_*: the time object of R_time on
   top of the time_mi_* functions; R_mtime_set_all installs them in R_time. Each one copies the 12-byte time to or from
   a scratch whose time follows an 8-byte header. */

#include "rcom/r_com.h"
#include <string.h>
#include "rcom/time_mi_2.h"

/* The scratch of the time_mi_* functions: an 8-byte header and the time. */
// src: OPENBN ref/rcom-1.1.0/r_mtime.c R_mtime_set_all
int R_mtime_set_all(void) {
    R_mtime_set();
    R_time_set_offset_func(R_mtime_offset);
    R_time_set_cmp_func(R_mtime_cmp);
    R_time_set_import_func(R_mtime_import);
    R_time_set_export_func(R_mtime_export);
    return 0;
}
