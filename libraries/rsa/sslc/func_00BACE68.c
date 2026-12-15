// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BACE68.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_PKEY_free: calls the certificate provider's function in slot 53 (SSL-C installs SSL_EVP_PKEY_free there,
   in SSLCERT_normal_setup); without one it reports a missing callback.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACE68.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_00720504[];

// src: PES6 src/overlays/https/func_00BACE68.c func_00BACE68
void SSLCERT_PKEY_free(EVP_PKEY *key) {
    typedef void (*Operation)(EVP_PKEY *key);
    Operation operation = (Operation)D_00720504[0];
    if (operation) {
        operation(key);
    } else {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x86);
    }
}
