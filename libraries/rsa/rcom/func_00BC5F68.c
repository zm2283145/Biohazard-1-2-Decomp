// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > func_00BC5F68.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_rand_meth_sha1: the SHA-1 based random generator, set up and reseeded on first use. */

/* the shared headers below still use these donor placeholders */
#define D_00C3F208 D_007186C8
#define D_00C3F240 md_rand_sha1
#define func_00BB6928 EVP_sha1_digest
#define func_00BC6428 md_ctrl
#include "http/byte_generator.h"

extern PalRandomState D_007186C8;

extern HttpsByteSource md_rand_sha1;

// src: PES6 src/overlays/https/func_00BC5F68.c func_00BC5F68
HttpsByteSource *R_rand_meth_sha1(s32 argument) {
    if (!(D_007186C8.flags & 2)) {
        s32 mode = 2;
        D_007186C8.flags |= 2;
        D_007186C8.secondarySeed = D_007186C8.seed;
        D_007186C8.method = EVP_sha1_digest();
        D_007186C8.digest = 0;
        md_ctrl(&md_rand_sha1, 16, &mode);
    }
    return &md_rand_sha1;
}

#ifdef VERSION_F2
unsigned int __tbl_D_007076C8_f2_0[14] __asm__("D_007076C8") __attribute__((section(".data.D_007076C8"))) = {
    0x03020100U, 0x07060504U, 0x0B0A0908U, 0x0F0E0D0CU, 0x13121110U, 0x17161514U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U,
};
extern unsigned char md_bytes[];
extern unsigned char md_seed[];
unsigned int __tbl_md_rand_sha1_f2_1[6] __asm__("md_rand_sha1") __attribute__((section(".data.md_rand_sha1"))) = {
    (unsigned int)&md_bytes, (unsigned int)&md_seed, (unsigned int)&md_ctrl, (unsigned int)&D_007186C8, 0x00000000U, 0x00000000U,
};
#else
unsigned int __tbl_D_007186C8_f1_0[14] __asm__("D_007186C8") __attribute__((section(".data.D_007186C8"))) = {
    0x03020100U, 0x07060504U, 0x0B0A0908U, 0x0F0E0D0CU, 0x13121110U, 0x17161514U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U,
};
extern unsigned char md_bytes[];
extern unsigned char md_seed[];
unsigned int __tbl_md_rand_sha1_f1_1[6] __asm__("md_rand_sha1") __attribute__((section(".data.md_rand_sha1"))) = {
    (unsigned int)&md_bytes, (unsigned int)&md_seed, (unsigned int)&md_ctrl, (unsigned int)&D_007186C8, 0x00000000U, 0x00000000U,
};
#endif
