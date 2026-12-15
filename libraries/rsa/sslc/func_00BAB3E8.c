// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BAB3E8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   sslcert_do_application_verify_cb: hands the certificate chain to the application's verify callback; 0 without one.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAB3E8.c. */

#include "http/rcom_certificate.h"

// src: PES6 src/overlays/https/func_00BAB3E8.c func_00BAB3E8
s32 sslcert_do_application_verify_cb(SSL *ssl, RcomCertificateChain *chain, RcomChainCallback callback) {
    if (!callback) {
        return 0;
    }
    return callback(ssl, chain->certificates, chain->count);
}
