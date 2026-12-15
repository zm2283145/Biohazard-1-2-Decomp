// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB3DC0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_CipherInit: EVP_EncryptInit or EVP_DecryptInit; a negative direction keeps the context's.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3DC0.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3E00 EVP_EncryptInit
#define func_00BB3E80 EVP_DecryptInit
#include "http/evp_cipher_state.h"

// src: PES6 src/overlays/https/func_00BB3DC0.c func_00BB3DC0
s32 EVP_CipherInit(CipherState *ctx, const PalCipher *cipher, const u8 *key, const u8 *iv, s32 encrypt) {
    if (encrypt < 0) {
        encrypt = ctx->encrypt;
    }
    if (encrypt) {
        return EVP_EncryptInit(ctx, cipher, key, iv);
    }
    return EVP_DecryptInit(ctx, cipher, key, iv);
}
