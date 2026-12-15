// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > rsa > sslc > func_00BAC8E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_STORE_set_verify_cb: the provider's function in slot 39; returns 0 without one.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC8E0.c. */

#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204B4[];

// src: PES6 src/overlays/https/func_00BAC8E0.c func_00BAC8E0
s32 SSLCERT_STORE_set_verify_cb(void *context, s32 value) {
    typedef s32 (*SetValue)(void *, s32);
    SetValue operation = (SetValue)D_007204B4[0];
    if (!operation) {
        return 0;
    }
    return operation(context, value);
}
