// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BACD90.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_PEM_read_bio_SSLCERT: calls the certificate provider's function in slot 33 (SSL-C installs
   PEM_read_bio_X509 there, in SSLCERT_normal_setup); without one it reports a missing callback and returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACD90.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204F8[];

// src: PES6 src/overlays/https/func_00BACD90.c func_00BACD90
X509 *SSLCERT_PEM_read_bio_SSLCERT(RcomFile *file, X509 **cert, RcomPasswordCallback password) {
    typedef X509 *(*Operation)(RcomFile *file, X509 **cert, RcomPasswordCallback password);
    Operation operation = (Operation)D_007204F8[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x85);
        return 0;
    }
    return operation(file, cert, password);
}
