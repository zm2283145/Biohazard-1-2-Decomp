// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BACF88.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_get_version: calls the certificate provider's function in slot 56. SSLCERT_set_field stores nothing for
   slot 56, so the slot stays empty and the call reports a missing callback and returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACF88.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_00720514[];

/* @bug: SSLCERT_normal_setup passes X509_get_version for slot 56, which SSLCERT_set_field ignores, so this always
   fails. */
// src: PES6 src/overlays/https/func_00BACF88.c func_00BACF88
s64 SSLCERT_get_version(X509 *cert) {
    typedef s64 (*Operation)(X509 *cert);
    Operation operation = (Operation)D_00720514[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x97);
        return 0;
    }
    return operation(cert);
}
