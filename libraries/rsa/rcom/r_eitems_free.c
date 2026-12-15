// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > r_eitems_free.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_eitems_free.c).
   R_EITEMS_free: frees a list, its items and its compacted block. */

#include "rcom/r_com.h"
#include "rcom/r_eitem.h"
#include "rcom/r_eitems.h"

// src: OPENBN ref/rcom-1.1.0/r_eitems_free.c R_EITEMS_free
#line 10

void R_EITEMS_free(R_EITEMS *eitems) {
    int i;

    for (i = 0; i < eitems->count; i++) {
        R_EITEM_free(eitems->items[i]);
    }

    if (eitems->items != 0) {
        R_free(eitems->items);
        eitems->items = 0;
    }
    if (eitems->extra != 0) {
        R_free(eitems->extra);
    }
    if (eitems->flags & 1) {
        R_free(eitems);
    }
}
