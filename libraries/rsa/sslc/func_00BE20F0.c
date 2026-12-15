// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE20F0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_EXTENSION_free: frees an extension and whatever its cache holds.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE20F0.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern void ASN1_OBJECT_free(ASN1_OBJECT *a);

extern void ASN1_STRING_free(ASN1_STRING *a);

// src: PES6 src/overlays/https/func_00BE20F0.c func_00BE20F0
void X509_EXTENSION_free(X509_EXTENSION *a) {
    if (a == 0) {
        return;
    }
    if ((a->argp != 0) && (a->ex_free != 0)) {
        a->ex_free(a);
    }
    ASN1_OBJECT_free(a->object);
    ASN1_STRING_free((ASN1_STRING *)a->value);
    R_free((char *)((char *)a));
}
