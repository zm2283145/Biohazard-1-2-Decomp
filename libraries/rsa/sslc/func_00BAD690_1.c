// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAD690_1.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   crypto_sslc_decrypt_init: starts decryption on the cipher's EVP context with a new key and IV; 10023 for a key of
   the wrong length. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3E00 EVP_DecryptInit
#include "http/cipher_adapter.h"

// src: PES6 src/overlays/https/func_00BAD690.c func_00BAD690
s32 crypto_sslc_decrypt_init(RcomCipher *context, const CipherBytes *key, const CipherBytes *iv) {
    const u8 *bytes = key ? key->bytes : 0;

    if (key && bytes && key->length != context->cipher->flags) {
        return 10023;
    }
    return EVP_DecryptInit(context->cipher, 0, bytes, iv->bytes) ? 0 : 10001;
}
