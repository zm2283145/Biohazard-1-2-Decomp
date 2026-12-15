// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > time_mi.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (time_mi.c). The machine-independent time of RCOM:
   time_mi_loffset and time_mi_cmp. The functions work on a 20-byte scratch: an 8-byte header and the 12-byte time
   (R_TimeMiPayload). */

#include "rcom/time_mi_2.h"

/* Compares two times field by field, the first signed, the other two unsigned; a 0 scratch stands
 * for a zero time. *result gets 1, -1 or 0; returns 0. */
// src: OPENBN ref/rcom-1.1.0/time_mi.c time_mi_cmp
int time_mi_cmp(void *scratch1, void *scratch2, int *result) {
    int ret = 0;
    R_TimeMiPayload zero = {0};
    R_TimeMiPayload *p1, *p2;
    int cmpResult;

    p1 = (scratch1 == 0) ? &zero : &((R_TimeMiScratch *)scratch1)->time;
    p2 = (scratch2 == 0) ? &zero : &((R_TimeMiScratch *)scratch2)->time;

    if (p1->secHi > p2->secHi) {
        cmpResult = 1;
    } else if (p1->secHi < p2->secHi) {
        cmpResult = -1;
    } else if ((unsigned int)p1->secLo > (unsigned int)p2->secLo) {
        cmpResult = 1;
    } else if ((unsigned int)p1->secLo < (unsigned int)p2->secLo) {
        cmpResult = -1;
    } else if ((unsigned int)p1->nsec > (unsigned int)p2->nsec) {
        cmpResult = 1;
    } else if ((unsigned int)p1->nsec < (unsigned int)p2->nsec) {
        cmpResult = -1;
    } else {
        cmpResult = 0;
    }

    *result = cmpResult;
    return ret;
}
