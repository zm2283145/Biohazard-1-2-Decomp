// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAC518.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_NAME_to_binary: calls the certificate provider's function in slot 31 (SSL-C installs i2d_X509_NAME there,
   in SSLCERT_normal_setup); without one it reports a missing callback and returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC518.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_0072048C[];

// src: PES6 src/overlays/https/func_00BAC518.c func_00BAC518
s32 SSLCERT_NAME_to_binary(X509_NAME *name, u8 **out) {
    typedef s32 (*Operation)(X509_NAME *name, u8 **out);
    Operation operation = (Operation)D_0072048C[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x83);
        return 0;
    }
    return operation(name, out);
}
