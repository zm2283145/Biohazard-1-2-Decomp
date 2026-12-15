// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BABE90.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_free: calls the certificate provider's function in slot 2 (SSL-C installs X509_free there, in
   SSLCERT_normal_setup); without one it reports a missing callback.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BABE90.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_0072043C[];

// src: PES6 src/overlays/https/func_00BABE90.c func_00BABE90
void SSLCERT_free(X509 *cert) {
    typedef void (*Operation)(X509 *cert);
    Operation operation = (Operation)D_0072043C[0];
    if (operation) {
        operation(cert);
    } else {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x70);
    }
}
