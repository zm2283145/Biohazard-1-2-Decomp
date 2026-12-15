// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BC7210.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl23_get_client_method: the client method for a negotiated protocol version: SSL 2, SSL 3 or TLS 1.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7210.c. */

#include "http/ssleay_091b_types.h"

extern SSL_METHOD *SSLv2_client_method(void);

extern SSL_METHOD *SSLv3_client_method(void);

extern SSL_METHOD *TLSv1_client_method(void);

// src: PES6 src/overlays/https/func_00BC7210.c func_00BC7210
SSL_METHOD *ssl23_get_client_method(int ver) {
    if (ver == 0x0002) {
        return SSLv2_client_method();
    } else if (ver == 0x0300) {
        return SSLv3_client_method();
    } else if (ver == 0x0301) {
        return TLSv1_client_method();
    } else {
        return (void *)0;
    }
}
