// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9F690.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_STRING_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F690.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00B9F690.c func_00B9F690
void ASN1_STRING_free(ASN1_STRING *a) {
    if (a == 0) {
        return;
    }
    if (a->data != 0) {
        R_free((char *)((char *)a->data));
    }
    R_free((char *)((char *)a));
}
