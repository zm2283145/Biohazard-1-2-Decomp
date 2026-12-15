// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA0AB0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_TYPE_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0AB0.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern void ASN1_TYPE_component_free(ASN1_TYPE *a);

// src: PES6 src/overlays/https/func_00BA0AB0.c func_00BA0AB0
void ASN1_TYPE_free(ASN1_TYPE *a) {
    if (a == 0) {
        return;
    }
    ASN1_TYPE_component_free(a);
    R_free((char *)((char *)((char *)a)));
}
