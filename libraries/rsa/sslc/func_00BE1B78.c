// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE1B78.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_REVOKED_free: frees a revoked-certificate entry.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1B78.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern void ASN1_STRING_free(ASN1_STRING *a);

extern void X509_EXTENSION_free(X509_EXTENSION *a);

// src: PES6 src/overlays/https/func_00BE1B78.c func_00BE1B78
void X509_REVOKED_free(X509_REVOKED *a) {
    if (a == 0) {
        return;
    }
    ASN1_STRING_free((ASN1_STRING *)a->serialNumber);
    ASN1_STRING_free((ASN1_STRING *)a->revocationDate);
    sk_pop_free(a->extensions, X509_EXTENSION_free);
    R_free((char *)((char *)a));
}
