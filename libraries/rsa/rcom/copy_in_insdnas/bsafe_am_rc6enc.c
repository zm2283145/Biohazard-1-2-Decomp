// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_am_rc6enc.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_rc6enc.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_rc6enc.c
/*
 * AM_RC6_ENCRYPT: the RC6 encryption method.
 */
#include "rcom/rc6.h"
#include "rcom/bsafe_aitype.h"

/* Returns the size of the context, 196 bytes; 9 when the number of rounds is not 20. */
static int RC6EncryptQuery(unsigned int *contextLen, void *unused, unsigned int *pver)
{
    if (*pver != 20)
        return 9;
    *contextLen = 196;
    return 0;
}

static int RC6EncryptOp(RC6_KEY *ctx, void *out, const void *in);

/* Sets up the context and the key schedule, with the init function made for the key's size (128, 192 or 256 bits)
 * or the general one. */
static int RC6EncryptInit(RC6_KEY *ctx, ITEM *key, unsigned int *pver)
{
    int (*initFn)(RC6_KEY *, ITEM *, int) = A_RC6Init_20;
    int keyBits = key->len * 8;
    unsigned int ver = *pver;

    ctx->rounds = ver;
    if (ver != 20)
        return 9;
    ctx->encrypt = A_RC6Encrypt_20;
    ctx->decrypt = RC6EncryptOp;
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

/* Encrypts one block. */
static int RC6EncryptOp(RC6_KEY *ctx, void *out, const void *in)
{
    return ctx->encrypt(ctx, out, in);
}

/* Stands in the method table for what this method cannot do (decrypt): returns 9. */
static int RC6EncryptRestart(void)
{
    return 9;
}

/* Returns the block length, 16 bytes. */
static int RC6EncryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 16;
    return 0;
}
