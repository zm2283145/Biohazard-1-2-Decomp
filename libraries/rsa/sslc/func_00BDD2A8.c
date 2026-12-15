// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDD2A8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_LOOKUP_ctrl: runs the method's control call; 1 when it has none, -1 without a method.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD2A8.c. */

#include "http/ssl_records.h"

// src: PES6 src/overlays/https/func_00BDD2A8.c func_00BDD2A8
int X509_LOOKUP_ctrl(X509_LOOKUP *ctx, int cmd, char *argc, long argl, char **ret) {
    if (ctx->method == 0) {
        return -1;
    }
    if (ctx->method->ctrl != 0) {
        return ctx->method->ctrl(ctx, cmd, argc, argl, ret);
    } else {
        return 1;
    }
}
