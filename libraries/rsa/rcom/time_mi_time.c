// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > time_mi_time.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (time_mi_time.c).
   time_mi_time: the current time from the console's clock, in whole seconds. */

#include <sys/time.h>
#include "nethttp/rcom-1.1.0/time_mi.h"

long sceGetTime(void);

/* Fills the scratch with the current time (gettimeofday): R_ERROR_BAD_VALUE when it fails, R_ERROR_NULL_ARG when the
 * scratch is 0. */
/* match: the PS2 clock gives whole seconds */
// src: OPENBN ref/rcom-1.1.0/time_mi_time.c time_mi_time
int time_mi_time(void *scratch) {
    long now;
    int ret;
    R_TimeMiScratch *p;

    ret = 0;
    p = scratch;

    if (scratch == 0) {
        ret = R_ERROR_NULL_ARG;
    } else {
        now = sceGetTime();
        if (now == -1) {
            ret = R_ERROR_BAD_VALUE;
        } else {
            p->time.nsec = 0;
            p->time.secLo = (int)now;
            p->time.secHi = 0;
        }
    }
    return ret;
}
