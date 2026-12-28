// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BC7270_3.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   TLSv1_client_method: the TLS 1 client method, built from the base method on first use.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7270.c. */

#include "http/client_method.h"

extern void *memcpy(void *, const void *, unsigned int);

extern int D_007199B8[];

extern PalClientMethod D_00720910;

extern const PalClientMethod *tlsv1_base_method(void);

extern struct ssl_st;

extern int ssl3_connect(struct ssl_st *);

extern SSL_METHOD *tls1_get_client_method(int version);

char D_0071F7A8[40] = "TLSv1 part of SSL-C 2.1.0 06-Mar-2001";

// src: PES6 src/overlays/https/func_00BC7270.c func_00BC7270
SSL_METHOD *TLSv1_client_method(void) {
    if (D_007199B8[0]) {
        D_007199B8[0] = 0;
        memcpy((char *)&D_00720910, (char *)tlsv1_base_method(), sizeof(PalClientMethod));
        D_00720910.base.ssl_connect = ssl3_connect;
        D_00720910.base.get_ssl_method = tls1_get_client_method;
    }
    return &D_00720910.base;
}

int D_007199B8[4] = {
    1, 0, (int)D_0071F7A8, 0,
};
