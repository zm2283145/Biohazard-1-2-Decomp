// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BC7270_2.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLv3_client_method: the SSL 3 client method, built from the base method on first use.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7270.c. */

#include "http/client_method.h"

extern void *memcpy(void *, const void *, unsigned int);

extern int D_00719278;

extern PalClientMethod D_007208B0;

extern const PalClientMethod *sslv3_base_method(void);

extern struct ssl_st;

extern int ssl3_connect(struct ssl_st *);

extern SSL_METHOD *ssl3_get_client_method(int version);

// src: PES6 src/overlays/https/func_00BC7270.c func_00BC7270
SSL_METHOD *SSLv3_client_method(void) {
    if (D_00719278) {
        D_00719278 = 0;
        memcpy((char *)&D_007208B0, (char *)sslv3_base_method(), sizeof(PalClientMethod));
        D_007208B0.base.ssl_connect = ssl3_connect;
        D_007208B0.base.get_ssl_method = ssl3_get_client_method;
    }
    return &D_007208B0.base;
}
