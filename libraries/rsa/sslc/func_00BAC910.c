// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAC910.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_STORE_get_by_subject: calls the certificate provider's function in slot 27 (SSL-C installs
   X509_STORE_get_by_subject there, in SSLCERT_normal_setup); without one it reports a missing callback and returns
   0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC910.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204A0[];

// src: PES6 src/overlays/https/func_00BAC910.c func_00BAC910
s32 SSLCERT_STORE_get_by_subject(X509_STORE_CTX *ctx, s32 type, X509_NAME *name, X509_OBJECT *out) {
    typedef s32 (*Operation)(X509_STORE_CTX *ctx, s32 type, X509_NAME *name, X509_OBJECT *out);
    Operation operation = (Operation)D_007204A0[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x93);
        return 0;
    }
    return operation(ctx, type, name, out);
}
