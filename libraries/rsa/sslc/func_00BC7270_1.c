// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BC7270_1.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLv2_client_method: the SSL 2 client method, built from the base method on first use.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7270.c. */

#include "http/client_method.h"

extern void *memcpy(void *, const void *, unsigned int);

extern int D_00718A10[];

extern PalClientMethod D_007207A0;

extern const PalClientMethod *sslv2_base_method(void);

extern struct ssl_st;

extern int ssl2_connect(struct ssl_st *);

extern SSL_METHOD *ssl2_get_client_method(int version);

// src: PES6 src/overlays/https/func_00BC7270.c func_00BC7270
SSL_METHOD *SSLv2_client_method(void) {
    if (D_00718A10[0]) {
        D_00718A10[0] = 0;
        memcpy((char *)&D_007207A0, (char *)sslv2_base_method(), sizeof(PalClientMethod));
        D_007207A0.base.ssl_connect = ssl2_connect;
        D_007207A0.base.get_ssl_method = ssl2_get_client_method;
    }
    return &D_007207A0.base;
}

extern unsigned char D_0071D868[];

int D_00718A10[4] = {
    1, 0, (int)D_0071D868, 0,
};
