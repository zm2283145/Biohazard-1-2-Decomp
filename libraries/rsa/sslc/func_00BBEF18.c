// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BBEF18.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   pk_rsa_verify: decrypts a signature with the public key and compares the end of the result with the expected
   bytes, reporting the answer in matches.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBEF18.c. */

#include "http/types_5.h"

typedef struct CryptoKey CryptoKey;

extern void *R_malloc(u32 bytes);

extern void R_free(void *data);

extern s32 pk_rsa_public_decrypt_sslc(CryptoKey *key, s32 mode, u8 *output, u32 *outputLength, u32 capacity,
                                      const u8 *input, u32 inputLength, s32 options);

extern int memcmp(const void *, const void *, u32);

// src: PES6 src/overlays/https/func_00BBEF18.c func_00BBEF18
s32 pk_rsa_verify(CryptoKey *key, s32 unused, const u8 *input, u32 *matches, u32 inputSize, const u8 *suffix,
                  u32 suffixSize, s32 options) {
    s32 result = 1;
    u8 *output = R_malloc(inputSize);
    u32 length;
    u32 equal = 0;
    if (output) {
        result = pk_rsa_public_decrypt_sslc(key, 4, output, &length, inputSize, input, inputSize, options);
        if (result == 0 && suffixSize <= length) {
            equal = memcmp(suffix, output + (length - suffixSize), suffixSize) == 0;
        }
    }
    if (matches) {
        *matches = equal;
    }
    if (output) {
        R_free(output);
    }
    return result;
}
