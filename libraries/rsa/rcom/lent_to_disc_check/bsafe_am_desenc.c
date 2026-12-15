// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > lent to disc check > bsafe_am_desenc.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_desenc.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_desenc.c
/*
 * AM_DES_ENCRYPT: the DES encryption method.
 */
#include "rcom/bsafe_amtype.h"
#include "rcom/descore.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/bsafe_kitype.h"


static int DESEncryptQuery(unsigned int *contextLen)
{
    *contextLen = 128;
    return 0;
}

static int DESEncryptSetup(DES_LONG *ctx, DES_LONG *key)
{
    DESEncryptInit(ctx, key);
    return 0;
}

static int DESEncryptBlock(DES_LONG *ctx, DES_LONG *out, DES_LONG *in)
{
    DES(ctx, out, in);
    return 0;
}

static int DESEncryptRestart(void)
{
    return 9;
}

static int DESEncryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 8;
    return 0;
}

extern A_BlockCipherAlga bsafe_am_desenc_A_DES_ENCRYPT_ALGA;

extern B_AlgorithmMethod AM_DES_ENCRYPT;
