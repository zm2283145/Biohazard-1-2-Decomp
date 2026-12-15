// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > r_time_scan.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_time.c).
   R_time_from_int: sets a time object from a number of seconds. */

#include "rcom/r_com.h"

// src: OPENBN ref/rcom-1.1.0/r_time.c R_time_from_int
int R_time_from_int(void *timeObj, int value) {
    unsigned long buf;
    unsigned char *p;

    p = (unsigned char *)&value;
    buf = ((unsigned long)(*(p++))) << 24;
    buf |= ((unsigned long)(*(p++))) << 16;
    buf |= ((unsigned long)(*(p++))) << 8;
    buf |= ((unsigned long)(*(p++)));
    return R_time_import(&buf, 4, R_TIME_FMT_SECONDS, timeObj);
}
