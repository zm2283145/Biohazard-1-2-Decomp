// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BACD00.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_do_verify_cb: calls the certificate provider's function in slot 30 (SSL-C installs sslcert_do_verify_cb
   there, in SSLCERT_normal_setup); without one it reports a missing callback and returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACD00.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204F0[];

// src: PES6 src/overlays/https/func_00BACD00.c func_00BACD00
s32 SSLCERT_do_verify_cb(SSL *ssl, RcomCertificateChain *chain, X509_STORE *store, RcomVerifyCallback verify,
                         void *argument, s64 *error) {
    typedef s32 (*Operation)(SSL *ssl, RcomCertificateChain *chain, X509_STORE *store, RcomVerifyCallback verify,
                             void *argument, s64 *error);
    Operation operation = (Operation)D_007204F0[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x64);
        return 0;
    }
    return operation(ssl, chain, store, verify, argument, error);
}
