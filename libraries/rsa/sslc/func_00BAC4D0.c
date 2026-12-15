// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAC4D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_NAME_from_binary: calls the certificate provider's function in slot 22 (SSL-C installs d2i_X509_NAME
   there, in SSLCERT_normal_setup); without one it reports a missing callback and returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC4D0.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_00720488[];

// src: PES6 src/overlays/https/func_00BAC4D0.c func_00BAC4D0
X509_NAME *SSLCERT_NAME_from_binary(X509_NAME **name, u8 **input, long length) {
    typedef X509_NAME *(*Operation)(X509_NAME **name, u8 **input, long length);
    Operation operation = (Operation)D_00720488[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x7d);
        return 0;
    }
    return operation(name, input, length);
}
