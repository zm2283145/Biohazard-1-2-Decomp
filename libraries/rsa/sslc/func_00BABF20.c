// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BABF20.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_digest: calls the certificate provider's function in slot 4 (SSL-C installs X509_digest there, in
   SSLCERT_normal_setup); without one it reports a missing callback and returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BABF20.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_00720444[];

// src: PES6 src/overlays/https/func_00BABF20.c func_00BABF20
s32 SSLCERT_digest(X509 *cert, EVP_MD *type, u8 *digest, u32 *length) {
    typedef s32 (*Operation)(X509 *cert, EVP_MD *type, u8 *digest, u32 *length);
    Operation operation = (Operation)D_00720444[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x6e);
        return 0;
    }
    return operation(cert, type, digest, length);
}
