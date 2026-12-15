// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BFD0E8_1.c */
/* netdnas: one-shot cipher over whole blocks with three 8-byte keys and an initial vector. Returns 0, or -1. The
   shape of the DNAS2 DES one-shots in open-bn's dnas2m11_des.c (make a cipher object, run it over the blocks,
   destroy it); the cipher and direction the maker sets up are not read here. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_0073ED78(const u8 key1[8], const u8 key2[8], const u8 key3[8], const u8 iv[8], DnasCipher **cipher);
extern s32 func_0073EF88(DnasCipher *cipher, const u8 *input, u8 *output, s32 blocks);
extern s32 func_0073F008(DnasCipher *cipher);

// src: PES6 src/overlays/https/func_00BFD0E8.c func_00BFD0E8
s32 func_0073FAC8(const u8 *input, const u8 key1[8], const u8 key2[8], const u8 key3[8], u8 *output, const u8 iv[8],
                  s32 blocks) {
    DnasCipher *cipher;

    if (func_0073ED78(key1, key2, key3, iv, &cipher) != 0) {
        return -1;
    }
    if (func_0073EF88(cipher, input, output, blocks) != 0) {
        return -1;
    }
    return func_0073F008(cipher) == 0 ? 0 : -1;
}
