// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BACB08.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_STORE_CTX_set_ex_data: calls the certificate provider's function in slot 46 (SSL-C installs
   X509_STORE_CTX_set_ex_data there, in SSLCERT_normal_setup); without one it reports a missing callback and returns
   0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACB08.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204D0[];

// src: PES6 src/overlays/https/func_00BACB08.c func_00BACB08
s32 SSLCERT_STORE_CTX_set_ex_data(X509_STORE_CTX *ctx, s32 index, char *value) {
    typedef s32 (*Operation)(X509_STORE_CTX *ctx, s32 index, char *value);
    Operation operation = (Operation)D_007204D0[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x91);
        return 0;
    }
    return operation(ctx, index, value);
}
