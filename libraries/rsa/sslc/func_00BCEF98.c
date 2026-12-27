// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BCEF98.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_get_version: the protocol's name.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCEF98.c. */

#include "http/ssl_records.h"


extern char D_0071E118[];


extern char D_0071E128[];

char D_0071E110[16] =
    "TLSv1\0\0\0"
    "SSLv3";

char D_0071E120[16] =
    "SSLv2\0\0\0"
    "unknown";

// src: PES6 src/overlays/https/func_00BCEF98.c func_00BCEF98
char *SSL_get_version(SSL *s) {
    if (s->version == 0x0301) {
        return D_0071E110 /* "TLSv1" */;
    } else if (s->version == 0x0300) {
        return D_0071E118 /* "SSLv3" */;
    } else if (s->version == 0x0002) {
        return D_0071E120 /* "SSLv2" */;
    } else {
        return D_0071E128 /* "unknown" */;
    }
}
