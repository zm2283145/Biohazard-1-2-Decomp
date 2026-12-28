// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BC7270.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLv23_client_method: the version-negotiating client method, built from the base method on first use.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7270.c. */

#include "http/client_method.h"

extern void *memcpy(void *, const void *, unsigned int);

extern int D_007189A0[];

extern PalClientMethod D_00720740;

extern const PalClientMethod *sslv23_base_method(void);

extern struct ssl_st;

extern int ssl23_connect(struct ssl_st *);

extern SSL_METHOD *ssl23_get_client_method(int version);

char D_0071D830[96] =
    "SSLv2/3 compatablity part of SSL-C 2.1.0 06-Mar-2001\0\0\0\0"
    "SSLv2 part of SSL-C 2.1.0 06-Mar-2001";

// src: PES6 src/overlays/https/func_00BC7270.c func_00BC7270
SSL_METHOD *SSLv23_client_method(void) {
    if (D_007189A0[0]) {
        D_007189A0[0] = 0;
        memcpy((char *)&D_00720740, (char *)sslv23_base_method(), sizeof(PalClientMethod));
        D_00720740.base.ssl_connect = ssl23_connect;
        D_00720740.base.get_ssl_method = ssl23_get_client_method;
    }
    return &D_00720740.base;
}

int D_007189A0[4] = {
    1, 0, (int)D_0071D830, 0,
};
