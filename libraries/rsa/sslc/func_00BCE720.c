// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BCE720.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_CTX_free: drops a reference to a context and, with the last, flushes its session cache and frees what it
   holds.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE720.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssl_lifetime.h"

extern ExtraMethods *get_sslc_global(void);

extern int R_locked_add(int *count, int change, int lock, const char *file, int line);


extern void CRYPTO_free_ex_data(STACK *methods, void *owner, CRYPTO_EX_DATA *data);

extern void sk_free(STACK *);

extern void SSLCERT_free(void *);

extern void SSLCERT_NAME_free(void *);

extern void ssl_cert_free(Cert *);

extern void SSL_CTX_flush_sessions(SSL_CTX *, int);

extern void lh_free(void *);

extern void SSLCERT_STORE_free(void *);

char D_0071E0E0[48] =
    "./ssl/../ssl/ssl_lib.c\0\0"
    "./ssl/../ssl/ssl_lib.c";

// src: PES6 src/overlays/https/func_00BCE720.c func_00BCE720
void SSL_CTX_free(SSL_CTX *ctx) {
    STACK *methods = get_sslc_global()->contextMethods;
    if (!ctx) {
        return;
    }
    if (R_locked_add(&ctx->references, -1, 12, D_0071E0E0, 1493) > 0) {
        return;
    }
    CRYPTO_free_ex_data(methods, ctx, &ctx->extra);
    if (ctx->sessions) {
        SSL_CTX_flush_sessions(ctx, 0);
        lh_free(ctx->sessions);
    }
    if (ctx->certStore) {
        SSLCERT_STORE_free(ctx->certStore);
    }
    if (ctx->cipherList) {
        sk_free(ctx->cipherList);
    }
    if (ctx->cipherListById) {
        sk_free(ctx->cipherListById);
    }
    if (ctx->defaultCert) {
        ssl_cert_free(ctx->defaultCert);
    }
    if (ctx->clientCA) {
        sk_pop_free(ctx->clientCA, SSLCERT_NAME_free);
    }
    if (ctx->extraCerts) {
        sk_pop_free(ctx->extraCerts, SSLCERT_free);
    }
    R_free(ctx);
}
