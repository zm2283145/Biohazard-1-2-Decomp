// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BACB98.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_STORE_CTX_get_error: calls the certificate provider's function in slot 48 (SSL-C installs
   X509_STORE_CTX_get_error there, in SSLCERT_normal_setup); without one it reports a missing callback and returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACB98.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204D8[];

// src: PES6 src/overlays/https/func_00BACB98.c func_00BACB98
s32 SSLCERT_STORE_CTX_get_error(X509_STORE_CTX *ctx) {
    typedef s32 (*Operation)(X509_STORE_CTX *ctx);
    Operation operation = (Operation)D_007204D8[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x8c);
        return 0;
    }
    return operation(ctx);
}
