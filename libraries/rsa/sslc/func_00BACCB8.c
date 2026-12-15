// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BACCB8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_do_application_cb: calls the certificate provider's function in slot 29 (SSL-C installs
   sslcert_do_application_verify_cb there, in SSLCERT_normal_setup); without one it reports a missing callback and
   returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACCB8.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204EC[];

// src: PES6 src/overlays/https/func_00BACCB8.c func_00BACCB8
s32 SSLCERT_do_application_cb(SSL *ssl, RcomCertificateChain *chain, RcomChainCallback callback) {
    typedef s32 (*Operation)(SSL *ssl, RcomCertificateChain *chain, RcomChainCallback callback);
    Operation operation = (Operation)D_007204EC[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x6f);
        return 0;
    }
    return operation(ssl, chain, callback);
}
