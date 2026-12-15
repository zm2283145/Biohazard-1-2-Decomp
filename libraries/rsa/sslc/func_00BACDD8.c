// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BACDD8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_from_binary_bio: calls the certificate provider's function in slot 34 (SSL-C installs d2i_X509_bio
   there, in SSLCERT_normal_setup); without one it reports a missing callback and returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACDD8.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204FC[];

// src: PES6 src/overlays/https/func_00BACDD8.c func_00BACDD8
X509 *SSLCERT_from_binary_bio(BIO *bio, X509 **cert) {
    typedef X509 *(*Operation)(BIO *bio, X509 **cert);
    Operation operation = (Operation)D_007204FC[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x71);
        return 0;
    }
    return operation(bio, cert);
}
