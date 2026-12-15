// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > rsa > sslc > func_00BACA78.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_STORE_CTX_get_ex_new_index: calls the certificate provider's function in slot 44 (SSL-C installs
   X509_STORE_CTX_get_ex_new_index there, in SSLCERT_normal_setup); without one it reports a missing callback and
   returns -1.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACA78.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204C8[];

// src: PES6 src/overlays/https/func_00BACA78.c func_00BACA78
s32 SSLCERT_STORE_CTX_get_ex_new_index(long number, char *argument, int (*create)(), int (*duplicate)(),
                                       void (*destroy)()) {
    typedef s32 (*GetIndex)(long, char *, int (*)(), int (*)(), void (*)());
    GetIndex operation = (GetIndex)D_007204C8[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x66);
        return -1;
    }
    return operation(number, argument, create, duplicate, destroy);
}
