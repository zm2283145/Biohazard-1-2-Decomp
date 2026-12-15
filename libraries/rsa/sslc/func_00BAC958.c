// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAC958.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_STORE_CTX_new: calls the certificate provider's function in slot 40 (SSL-C installs X509_STORE_CTX_new
   there, in SSLCERT_normal_setup); without one it reports a missing callback and returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC958.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204B8[];

// src: PES6 src/overlays/https/func_00BAC958.c func_00BAC958
X509_STORE_CTX *SSLCERT_STORE_CTX_new(void) {
    typedef X509_STORE_CTX *(*Operation)(void);
    Operation operation = (Operation)D_007204B8[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x99);
        return 0;
    }
    return operation();
}
