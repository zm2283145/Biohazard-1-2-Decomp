// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BACB50.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_STORE_CTX_get_ex_data: calls the certificate provider's function in slot 47 (SSL-C installs
   X509_STORE_CTX_get_ex_data there, in SSLCERT_normal_setup); without one it reports a missing callback and returns
   0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACB50.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204D4[];

// src: PES6 src/overlays/https/func_00BACB50.c func_00BACB50
char *SSLCERT_STORE_CTX_get_ex_data(X509_STORE_CTX *ctx, s32 index) {
    typedef char *(*Operation)(X509_STORE_CTX *ctx, s32 index);
    Operation operation = (Operation)D_007204D4[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x8e);
        return 0;
    }
    return operation(ctx, index);
}
