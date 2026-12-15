// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDD210.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_LOOKUP_free: runs the method's destructor and frees the lookup.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD210.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssl_records.h"

// src: PES6 src/overlays/https/func_00BDD210.c func_00BDD210
void X509_LOOKUP_free(X509_LOOKUP *ctx) {
    if (ctx == 0) {
        return;
    }
    if ((ctx->method != 0) && (ctx->method->free_item != 0)) {
        ctx->method->free_item(ctx);
    }
    R_free((char *)ctx);
}
