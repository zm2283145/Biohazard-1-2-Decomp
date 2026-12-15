// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > lent to disc check > bsafe_am_rc6dec.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_rc6dec.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_rc6dec.c
/*
 * AM_RC6_DECRYPT: the RC6 decryption method.
 */
#include "rcom/bsafe_amtype.h"
#include "rcom/rc6.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/bsafe_kitype.h"


static int RC6DecryptQuery(unsigned int *contextLen, void *unused, unsigned int *pver)
{
    if (*pver != 20)
        return 9;
    *contextLen = 196;
    return 0;
}

static int RC6DecryptRestart(void);

static int RC6DecryptInit(RC6_KEY *ctx, ITEM *key, unsigned int *pver)
{
    int (*initFn)(RC6_KEY *, ITEM *, int) = A_RC6Init_20;
    int keyBits = key->len * 8;
    unsigned int ver = *pver;

    ctx->rounds = ver;
    if (ver != 20)
        return 9;
    ctx->encrypt = RC6DecryptRestart;
    ctx->decrypt = A_RC6Decrypt_20;
    switch (keyBits) {
    case 128:
        initFn = A_RC6Init_20_128;
        break;
    case 192:
        initFn = A_RC6Init_20_192;
        break;
    case 256:
        initFn = A_RC6Init_20_256;
        break;
    }
    return initFn(ctx, key, ver);
}

static int RC6DecryptOp(RC6_KEY *ctx, void *out, const void *in)
{
    return ctx->decrypt(ctx, out, in);
}

static int RC6DecryptRestart(void)
{
    return 9;
}

static int RC6DecryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 16;
    return 0;
}

extern A_BlockCipherAlga bsafe_am_rc6dec_A_RC6_DECRYPT_ALGA;

extern B_AlgorithmMethod AM_RC6_DECRYPT;
