// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDDAE8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_STORE_CTX_init.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDAE8.c. */

#include "http/m2c.h"

/* the state of a certificate verification, as SSLeay's X509_STORE_CTX starts */
typedef struct {
    /* 0x00 */ s32 ctx;
    /* 0x04 */ s32 current_method;
    /* 0x08 */ s32 cert;
    /* 0x0C */ s32 untrusted;
    /* 0x10 */ s32 depth;
    /* 0x14 */ s32 valid;
    /* 0x18 */ s32 last_untrusted;
    /* 0x1C */ s32 chain;
    /* 0x20 */ s32 error_depth;
    /* 0x24 */ s32 error;
    /* 0x28 */ s32 current_cert;
} StoreCtx;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

extern void CRYPTO_new_ex_data(s32, s32, s32);

extern s32 D_00719AB8;

// src: PES6 src/overlays/https/func_00BDDAE8.c func_00BDDAE8
void X509_STORE_CTX_init(s32 ctx, s32 store, s32 cert, s32 untrusted) {
    s32 *exData;

    exData = ctx + 0x2C;
    ((StoreCtx *)ctx)->ctx = store;
    ((StoreCtx *)ctx)->cert = cert;
    ((StoreCtx *)ctx)->current_method = 0;
    ((StoreCtx *)ctx)->valid = 0;
    ((StoreCtx *)ctx)->last_untrusted = 0;
    ((StoreCtx *)ctx)->chain = 0;
    ((StoreCtx *)ctx)->error_depth = 0;
    ((StoreCtx *)ctx)->error = 0;
    ((StoreCtx *)ctx)->current_cert = 0;
    ((StoreCtx *)ctx)->untrusted = untrusted;
    ((StoreCtx *)ctx)->depth = 0xA;
    memset_call(exData, 0, 8);
    CRYPTO_new_ex_data(D_00719AB8, ctx, (s32)exData);
}
