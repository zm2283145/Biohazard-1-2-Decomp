// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAC0D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_get_issuer_name: calls the certificate provider's function in slot 10 (SSL-C installs X509_get_issuer_name
   there, in SSLCERT_normal_setup); without one it reports a missing callback and returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC0D0.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_0072045C[];

// src: PES6 src/overlays/https/func_00BAC0D0.c func_00BAC0D0
X509_NAME *SSLCERT_get_issuer_name(X509 *cert) {
    typedef X509_NAME *(*Operation)(X509 *cert);
    Operation operation = (Operation)D_0072045C[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x72);
        return 0;
    }
    return operation(cert);
}
