// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BACE20.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_PKEY_new: calls the certificate provider's function in slot 52 (SSL-C installs SSL_EVP_PKEY_new there, in
   SSLCERT_normal_setup); without one it reports a missing callback and returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACE20.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_00720500[];

// src: PES6 src/overlays/https/func_00BACE20.c func_00BACE20
EVP_PKEY *SSLCERT_PKEY_new(void) {
    typedef EVP_PKEY *(*Operation)(void);
    Operation operation = (Operation)D_00720500[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x87);
        return 0;
    }
    return operation();
}
