// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAC488.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_NAME_cmp: calls the certificate provider's function in slot 21 (SSL-C installs X509_NAME_cmp there, in
   SSLCERT_normal_setup); without one it reports a missing callback and returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC488.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_00720484[];

// src: PES6 src/overlays/https/func_00BAC488.c func_00BAC488
s32 SSLCERT_NAME_cmp(X509_NAME *a, X509_NAME *b) {
    typedef s32 (*Operation)(X509_NAME *a, X509_NAME *b);
    Operation operation = (Operation)D_00720484[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x79);
        return 0;
    }
    return operation(a, b);
}
