// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDDBA0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_STORE_CTX_cleanup: frees the verified chain and the context's extra data.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDBA0.c. */

#include "http/ssl_records.h"

extern void *memset(void *, int, size_t);

extern void CRYPTO_free_ex_data(STACK *meth, char *obj, CRYPTO_EX_DATA *ad);

extern void X509_free(X509 *a);

extern STACK *D_00719AB8;

// src: PES6 src/overlays/https/func_00BDDBA0.c func_00BDDBA0
void X509_STORE_CTX_cleanup(X509_STORE_CTX *ctx) {
    if (ctx->chain != 0) {
        sk_pop_free(ctx->chain, X509_free);
        ctx->chain = (void *)0;
    }
    CRYPTO_free_ex_data(D_00719AB8, (char *)ctx, &ctx->ex_data);
    memset(&ctx->ex_data, 0, sizeof(CRYPTO_EX_DATA));
}
