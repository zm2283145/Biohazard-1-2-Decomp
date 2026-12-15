// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BC6898.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: RSA_set.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC6898.c. */

#include "http/m2c.h"

/* an RSA key, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 eitems;
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ s32 pk_ctx;
    /* 0x10 */ s32 references;
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ void *extra_buf;
} RsaKey;

s32 R_EITEMS_add(s32, M2C_UNK, s32, M2C_UNK, s32, s32, M2C_UNK);

// src: PES6 src/overlays/https/func_00BC6898.c func_00BC6898
s32 RSA_set(void *rsa, s32 id, s32 data, s32 length) {
    return R_EITEMS_add(((RsaKey *)rsa)->eitems, 0x10, id, 0, data, length, 0x12) == 0;
}
