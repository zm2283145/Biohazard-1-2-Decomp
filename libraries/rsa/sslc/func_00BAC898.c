// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAC898.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_STORE_set_default_paths: calls the certificate provider's function in slot 38 (SSL-C installs
   X509_STORE_set_default_paths there, in SSLCERT_normal_setup); without one it reports a missing callback and
   returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC898.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204B0[];

// src: PES6 src/overlays/https/func_00BAC898.c func_00BAC898
s32 SSLCERT_STORE_set_default_paths(X509_STORE *store) {
    typedef s32 (*Operation)(X509_STORE *store);
    Operation operation = (Operation)D_007204B0[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x68);
        return 0;
    }
    return operation(store);
}
