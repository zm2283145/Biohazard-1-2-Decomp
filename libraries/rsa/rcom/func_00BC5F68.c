// cc: ee-gcc2.9-991111 -O2 -G0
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
