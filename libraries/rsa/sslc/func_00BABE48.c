// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BABE48.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_new: calls the certificate provider's function in slot 1 (SSL-C installs X509_new there, in
   SSLCERT_normal_setup); without one it reports a missing callback and returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BABE48.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_00720438[];

// src: PES6 src/overlays/https/func_00BABE48.c func_00BABE48
X509 *SSLCERT_new(void) {
    typedef X509 *(*Operation)(void);
    Operation operation = (Operation)D_00720438[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x84);
        return 0;
    }
    return operation();
}
