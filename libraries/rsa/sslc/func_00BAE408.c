// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAE408.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: crypto_sslc_random_set_info.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE408.c. */

#include "http/m2c.h"

/* a random generator's context, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ s32 unk_14;
} RandCtx;

// src: PES6 src/overlays/https/func_00BAE408.c func_00BAE408
s32 crypto_sslc_random_set_info(void **ctx, s32 id, s32 *value) {
    s32 status;

    status = 0;
    if (id == 0xC) {
        ((RandCtx *)*ctx)->unk_14 = (s32)*value;
    } else {
        status = 0x2722;
    }
    return status;
}
