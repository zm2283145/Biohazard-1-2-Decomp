// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > dh > dh_size.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (dh_size.c).
   DH_size: the length of the prime in bytes, not counting a leading zero. */

#include <stdio.h>
#include "rcom/r_eitems.h"
#include "ssl/crypto/dh/dh.h"

/* The DH object of SSL-C: the key is an R_EITEMS list and the operations go through a PK_CTX that
 * DH_new_meth creates. */
// src: OPENBN ref/sslc-2.1.0/crypto/dh/dh_size.c DH_size
int DH_size(DH *dh) {
    R_EITEM *item;
    int result = 0;

    if (R_EITEMS_find_item(dh->eitems, 18, 1, 0, &item, 0) == 0) {
        result = item->length;
        if (result > 0) {
            if (item->data[0] == 0) {
                result -= 1;
            }
        }
    }
    return result;
}
