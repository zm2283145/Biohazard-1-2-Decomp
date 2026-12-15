// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BFCEB8_f2.c */
/* insdnas: one-shot cipher over whole blocks with an 8-byte key and initial vector. Returns 0, or -1. The shape of
   the DNAS2 DES one-shots in open-bn's dnas2m11_des.c (make a cipher object, run it over the blocks, destroy it);
   the cipher and direction the maker sets up are not read here. File 2's insdnas copy of netdnas's func_0072F960. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006D3C48(const u8 key[8], const u8 iv[8], DnasCipher **cipher);
extern s32 func_006D4058(DnasCipher *cipher, const u8 *input, u8 *output, s32 blocks);
extern s32 func_006D4110(DnasCipher *cipher);

// src: PES6 src/overlays/https/func_00BFCEB8.c func_00BFCEB8
s32 func_006D49E8(const u8 *input, const u8 key[8], u8 *output, const u8 iv[8], s32 blocks) {
    DnasCipher *cipher;

    if (func_006D3C48(key, iv, &cipher) != 0) {
        return -1;
    }
    if (func_006D4058(cipher, input, output, blocks) != 0) {
        return -1;
    }
    return func_006D4110(cipher) == 0 ? 0 : -1;
}
