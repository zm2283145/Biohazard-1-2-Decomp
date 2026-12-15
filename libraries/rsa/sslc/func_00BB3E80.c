// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB3E80.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_DecryptInit: selects the cipher if one is given and sets it up for decryption.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3E80.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3B50 EVP_CIPHER_CTX_set_cipher
#define func_00BB3E80 EVP_DecryptInit
#include "http/evp_cipher_state.h"

// src: PES6 src/overlays/https/func_00BB3E80.c func_00BB3E80
s32 EVP_DecryptInit(CipherState *ctx, const PalCipher *cipher, const u8 *key, const u8 *iv) {
    if (cipher && !EVP_CIPHER_CTX_set_cipher(ctx, cipher)) {
        return 0;
    }
    ctx->cipher->init(ctx, key, iv, 0);
    ctx->used = ctx->encrypt = 0;
    return 1;
}
