// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BC6E60.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_RSAPrivateKey: decodes a PKCS#1 private key into an RSA object, making one when the caller has none. */

/* the shared headers below still use these donor placeholders */
#define func_00BBF9F0 PK_decode_rsa_private_key
#define func_00BC0210 R_EITEMS_compact
#define func_00BC6730 RSA_free
#define func_00BC67C8 RSA_new
#include "http/rsa_encoding.h"

/* @bug: *input is not advanced past the key, unlike SSLeay's d2i functions. */
// src: PES6 src/overlays/https/func_00BC6E60.c func_00BC6E60
struct rsa_st *d2i_RSAPrivateKey(struct rsa_st **owner, u8 **input, long length) {
    u64 consumed;
    struct rsa_st *rsa = 0;

    if (owner) {
        rsa = *owner;
    }
    if (!rsa) {
        rsa = (struct rsa_st *)RSA_new();
        if (!rsa) {
            goto done;
        }
    }
    if (PK_decode_rsa_private_key(((struct HttpsExtendedPropertyContext *)rsa)->parameters, *input, length,
                                  &consumed) ||
        R_EITEMS_compact(((struct HttpsExtendedPropertyContext *)rsa)->parameters, 0)) {
        if (!owner || *owner != rsa) {
            RSA_free(rsa);
        }
        rsa = 0;
    }
done:
    if (rsa && owner) {
        *owner = rsa;
    }
    return rsa;
}
