// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD8670.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_CIPHER_get_version: the protocol family of a cipher, from the top byte of its identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8670.c. */

#include "http/ssleay_091b_types.h"

extern char D_0071F540[];

extern char D_0071F548[];

extern char D_0071F308[];

extern char D_0071F4B0[];

// src: PES6 src/overlays/https/func_00BD8670.c func_00BD8670
char *SSL_CIPHER_get_version(SSL_CIPHER *c) {
    int i;
    if (c == ((void *)0)) {
        return D_0071F540 /* "(NONE)" */;
    }
    i = (int)(c->id >> 24L);
    if (i == 3) {
        return D_0071F548 /* "TLSv1/SSLv3" */;
    } else if (i == 2) {
        return D_0071F308 /* "SSLv2" */;
    } else {
        return D_0071F4B0 /* "unknown" */;
    }
}
