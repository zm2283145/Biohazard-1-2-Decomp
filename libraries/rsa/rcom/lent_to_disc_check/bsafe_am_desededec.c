// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > lent to disc check > bsafe_am_desededec.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_desededec.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_desededec.c
/*
 * AM_DES_EDE_DECRYPT: the triple DES (EDE) decryption method. The context holds three key
 * schedules of 32 words; the key is three 8-byte DES keys.
 */
#include "rcom/bsafe_amtype.h"
#include "rcom/descore.h"
#include "rcom/desimpl.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/bsafe_kitype.h"


static int DESEDEDecryptQuery(unsigned int *contextLen)
{
    *contextLen = 384;
    return 0;
}

static int DESEDEDecryptSetup(DES_LONG *ctx, DES_LONG *key)
{
    DESDecryptInit(ctx + 64, key);
    DESEncryptInit(ctx + 32, key + 2);
    DESDecryptInit(ctx, key + 4);
    return 0;
}

static int DESEDEDecryptBlock(void *ctx, void *out, void *in)
{
    DES_EDE(ctx, out, in);
    return 0;
}

static int DESEDEDecryptRestart(void)
{
    return 9;
}

static int DESEDEDecryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 8;
    return 0;
}

extern A_BlockCipherAlga bsafe_am_desededec_A_DES_EDE_DECRYPT_ALGA;

extern B_AlgorithmMethod AM_DES_EDE_DECRYPT;
