// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDA088.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   tls1_get_client_method: the TLS 1 client method for version 3.1.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDA088.c. */

#include "http/ssleay_091b_types.h"

extern SSL_METHOD *TLSv1_client_method();

// src: PES6 src/overlays/https/func_00BDA088.c func_00BDA088
SSL_METHOD *tls1_get_client_method(int ver) {
    if (ver == 0x0301) {
        return TLSv1_client_method();
    } else {
        return (void *)0;
    }
}
