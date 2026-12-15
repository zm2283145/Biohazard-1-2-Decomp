// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BACD48.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_check_private_key: calls the certificate provider's function in slot 32 (SSL-C installs
   X509_check_private_key there, in SSLCERT_normal_setup); without one it reports a missing callback and returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACD48.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204F4[];

// src: PES6 src/overlays/https/func_00BACD48.c func_00BACD48
s32 SSLCERT_check_private_key(X509 *cert, EVP_PKEY *key) {
    typedef s32 (*Operation)(X509 *cert, EVP_PKEY *key);
    Operation operation = (Operation)D_007204F4[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x6d);
        return 0;
    }
    return operation(cert, key);
}
