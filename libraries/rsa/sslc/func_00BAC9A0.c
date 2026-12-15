// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAC9A0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_STORE_CTX_init: calls the certificate provider's function in slot 41 (SSL-C installs X509_STORE_CTX_init
   there, in SSLCERT_normal_setup); without one it reports a missing callback.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC9A0.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204BC[];

// src: PES6 src/overlays/https/func_00BAC9A0.c func_00BAC9A0
void SSLCERT_STORE_CTX_init(X509_STORE_CTX *ctx, X509_STORE *store, X509 *cert, STACK *chain) {
    typedef void (*Operation)(X509_STORE_CTX *ctx, X509_STORE *store, X509 *cert, STACK *chain);
    Operation operation = (Operation)D_007204BC[0];
    if (operation) {
        operation(ctx, store, cert, chain);
    } else {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x8f);
    }
}
