// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB5B10.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   HMAC: one-shot HMAC of a block, into output or a static buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5B10.c. */

#include "http/types_5.h"

typedef struct HmacContext HmacContext;

typedef struct env_md_st DigestMethod;

extern u8 D_007206F8[];

extern HmacContext *HMAC_new(void);

extern int HMAC_Init(HmacContext *, const u8 *key, int keyLen, const DigestMethod *digest);

extern void HMAC_Update(HmacContext *, const u8 *data, int length);

extern int HMAC_Final(HmacContext *, u8 *output, unsigned int *size);

extern void HMAC_free(HmacContext *);

// src: PES6 src/overlays/https/func_00BB5B10.c func_00BB5B10
u8 *HMAC(const DigestMethod *digest, const u8 *key, int keyLen, const u8 *data, int length, u8 *output,
         unsigned int *size) {
    u8 *result = 0;
    HmacContext *ctx;
    if (!output) {
        output = D_007206F8;
    }
    ctx = HMAC_new();
    if (HMAC_Init(ctx, key, keyLen, digest)) {
        HMAC_Update(ctx, data, length);
        result = HMAC_Final(ctx, output, size) ? output : 0;
    }
    if (ctx) {
        HMAC_free(ctx);
    }
    return result;
}
