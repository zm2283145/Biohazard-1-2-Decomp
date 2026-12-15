// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BFCE30.c */
/* netdnas: one-shot cipher over whole blocks with one 8-byte key. Returns 0, or -1. The shape of the DNAS2 DES
   one-shots in open-bn's dnas2m11_des.c (make a cipher object, run it over the blocks, destroy it); the cipher and
   direction the maker sets up are not read here. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_0072E6D0(const u8 key[8], DnasCipher **cipher);
extern s32 func_0072EBD0(DnasCipher *cipher, const u8 *input, u8 *output, s32 blocks);
extern s32 func_0072EC88(DnasCipher *cipher);

// src: PES6 src/overlays/https/func_00BFCE30.c func_00BFCE30
s32 func_0072F450(const u8 *input, const u8 key[8], u8 *output, s32 blocks) {
    DnasCipher *cipher;

    if (func_0072E6D0(key, &cipher) != 0) {
        return -1;
    }
    if (func_0072EBD0(cipher, input, output, blocks) != 0) {
        return -1;
    }
    return func_0072EC88(cipher) == 0 ? 0 : -1;
}
