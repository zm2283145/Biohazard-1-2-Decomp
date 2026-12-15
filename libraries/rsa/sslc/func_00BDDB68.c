// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDDB68.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_STORE_CTX_free: cleans a context that has a chain and frees it.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDB68.c. */

#include "nethttp/sslc/mem.h"
#include "http/types_5.h"

typedef struct {
    u8 reserved00[0x1c];
    s32 chain;
} StoreContext;

extern void X509_STORE_CTX_cleanup(StoreContext *);

// src: PES6 src/overlays/https/func_00BDDB68.c func_00BDDB68
void X509_STORE_CTX_free(StoreContext *context) {
    if (context->chain != 0) {
        X509_STORE_CTX_cleanup(context);
    }
    R_free((void *)context);
}
