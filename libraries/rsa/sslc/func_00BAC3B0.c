// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAC3B0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_NAME_free: calls the certificate provider's function in slot 17 (SSL-C installs X509_NAME_free there, in
   SSLCERT_normal_setup); without one it reports a missing callback.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC3B0.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_00720478[];

// src: PES6 src/overlays/https/func_00BAC3B0.c func_00BAC3B0
void SSLCERT_NAME_free(X509_NAME *name) {
    typedef void (*Operation)(X509_NAME *name);
    Operation operation = (Operation)D_00720478[0];
    if (operation) {
        operation(name);
    } else {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x7c);
    }
}
