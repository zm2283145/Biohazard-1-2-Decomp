// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BABFF8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_reference_inc: calls the certificate provider's function in slot 7 (SSL-C installs X509_reference_inc
   there, in SSLCERT_normal_setup); without one it reports a missing callback.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BABFF8.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_00720450[];

// src: PES6 src/overlays/https/func_00BABFF8.c func_00BABFF8
void SSLCERT_reference_inc(X509 *cert) {
    typedef s32 (*Operation)(X509 *cert);
    Operation operation = (Operation)D_00720450[0];
    if (operation) {
        operation(cert);
    } else {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x88);
    }
}
