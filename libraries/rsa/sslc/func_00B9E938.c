// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9E938.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_OBJECT_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E938.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00B9E938.c func_00B9E938
void ASN1_OBJECT_free(ASN1_OBJECT *a) {
    if (a == 0) {
        return;
    }
    if (a->flags & 0x04) {
        if (a->sn != 0) {
            R_free((char *)a->sn);
        }
        if (a->ln != 0) {
            R_free((char *)a->ln);
        }
        a->sn = (a->ln = (void *)0);
    }
    if (a->flags & 0x08) {
        if (a->data != 0) {
            R_free((char *)a->data);
        }
        a->data = (void *)0;
        a->length = 0;
    }
    if (a->flags & 0x01) {
        R_free((char *)((char *)a));
    }
}
