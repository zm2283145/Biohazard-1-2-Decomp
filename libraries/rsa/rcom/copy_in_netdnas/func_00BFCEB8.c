// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BFCEB8.c */
/* netdnas: one-shot cipher over whole blocks with an 8-byte key and initial vector. Returns 0, or -1. The shape of
   the DNAS2 DES one-shots in open-bn's dnas2m11_des.c (make a cipher object, run it over the blocks, destroy it);
   the cipher and direction the maker sets up are not read here. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_0072EF28(const u8 key[8], const u8 iv[8], DnasCipher **cipher);

// src: PES6 src/overlays/https/func_00BFCEB8.c func_00BFCEB8
s32 func_0072F960(const u8 *input, const u8 key[8], u8 *output, const u8 iv[8], s32 blocks) {
    DnasCipher *cipher;

    if (func_0072EF28(key, iv, &cipher) != 0) {
        return -1;
    }
    if (func_0072F338(cipher, input, output, blocks) != 0) {
        return -1;
    }
    return func_0072F3F0(cipher) == 0 ? 0 : -1;
}
