// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > r_mem_ctrl.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_mem.c).
   R_mem_ctrl: reads and changes the memory debugging mode bits. */

/* the donor headers' and sources' names for these */
#define mh_mode D_00718680
#include "rcom/r_com.h"
#include <stdlib.h>

extern int mh_mode;

int D_00718680 = 0;

/* Case 0 clears bit 0, 1 sets it, 2 sets bit 1 when bit 0 is set, 3 clears bit 1, 8 rereads the
 * mode; the others change nothing. Returns the mode read at the start. */
// src: OPENBN ref/rcom-1.1.0/r_mem.c R_mem_ctrl
int R_mem_ctrl(int mode) {
    int ret;

    ret = mh_mode;

    switch (mode) {
    case 1:
        mh_mode = mh_mode | 1;
        break;
    case 0:
        mh_mode = mh_mode & ~1;
        break;
    case 3:
        mh_mode = mh_mode & ~2;
        break;
    case 2:
        if (mh_mode & 1) {
            mh_mode = mh_mode | 2;
        }
        break;
    case 8:
        ret = mh_mode;
        break;
    default:
        break;
    }
    return ret;
}
