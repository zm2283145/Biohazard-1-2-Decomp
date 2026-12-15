// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BACEF8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_PKEY_from_PUBKEY_binary: calls the certificate provider's function in slot 54 (SSL-C installs
   sslcert_do_d2i_PublicKey there, in SSLCERT_normal_setup); without one it reports a missing callback and returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACEF8.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_0072050C[];

// src: PES6 src/overlays/https/func_00BACEF8.c func_00BACEF8
EVP_PKEY *SSLCERT_PKEY_from_PUBKEY_binary(s32 type, EVP_PKEY **out, u8 **input, long length) {
    typedef EVP_PKEY *(*Operation)(s32 type, EVP_PKEY **out, u8 **input, long length);
    Operation operation = (Operation)D_0072050C[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x6c);
        return 0;
    }
    return operation(type, out, input, length);
}
