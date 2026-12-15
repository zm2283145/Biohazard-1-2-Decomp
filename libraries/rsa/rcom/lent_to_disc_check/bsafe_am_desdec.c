// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > lent to disc check > bsafe_am_desdec.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_desdec.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_desdec.c
/*
 * AM_DES_DECRYPT: the DES decryption method.
 */
#include "rcom/bsafe_amtype.h"
#include "rcom/descore.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/bsafe_kitype.h"


static int DESDecryptQuery(unsigned int *contextLen)
{
    *contextLen = 128;
    return 0;
}

static int DESDecryptSetup(DES_LONG *ctx, DES_LONG *key)
{
    DESDecryptInit(ctx, key);
    return 0;
}

static int DESDecryptBlock(DES_LONG *ctx, DES_LONG *out, DES_LONG *in)
{
    DES(ctx, out, in);
    return 0;
}

static int DESDecryptRestart(void)
{
    return 9;
}

static int DESDecryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 8;
    return 0;
}

extern A_BlockCipherAlga bsafe_am_desdec_A_DES_DECRYPT_ALGA;

extern B_AlgorithmMethod AM_DES_DECRYPT;
