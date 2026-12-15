// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BC65C0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_enable_RSA: installs SSL's RSA signing and verification functions in the RSA layer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC65C0.c. */

#include "http/signature_methods.h"

extern s32 rsa_sign_cb(s32, const u8 *, u32, u8 *, u32 *, void *);

extern void RSA_set_sign_cb(PalSignMethod);

extern s32 rsa_verify_cb(s32, const u8 *, u32, const u8 *, u32, void *);

extern void RSA_set_verify_cb(PalVerifyMethod);

extern s32 rsa_sign_ASN1_OCTET_STRING_cb(s32, const u8 *, u32, u8 *, u32 *, void *);

extern void RSA_set_ASN1_OCTET_sign_cb(PalSignMethod);

extern s32 rsa_verify_ASN1_OCTET_STRING_cb(s32, const u8 *, u32, const u8 *, u32, void *);

extern void RSA_set_ASN1_OCTET_verify_cb(PalVerifyMethod);

// src: PES6 src/overlays/https/func_00BC65C0.c func_00BC65C0
s32 SSL_enable_RSA(void) {
    RSA_set_sign_cb(rsa_sign_cb);
    RSA_set_verify_cb(rsa_verify_cb);
    RSA_set_ASN1_OCTET_sign_cb(rsa_sign_ASN1_OCTET_STRING_cb);
    RSA_set_ASN1_OCTET_verify_cb(rsa_verify_ASN1_OCTET_STRING_cb);
    return 1;
}
