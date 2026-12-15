// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_am_desededec.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_desededec.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_desededec.c
/*
 * AM_DES_EDE_DECRYPT: the triple DES (EDE) decryption method. The context holds three key
 * schedules of 32 words; the key is three 8-byte DES keys.
 */
#include "rcom/descore.h"
#include "rcom/desimpl.h"

/* Returns the size of the context, 384 bytes. */
static int DESEDEDecryptQuery(unsigned int *contextLen)
{
    *contextLen = 384;
    return 0;
}

/* Builds the three key schedules in the order that decrypts: third key, second, first. */
static int DESEDEDecryptSetup(DES_LONG *ctx, DES_LONG *key)
{
    DESDecryptInit(ctx + 64, key);
    DESEncryptInit(ctx + 32, key + 2);
    DESDecryptInit(ctx, key + 4);
    return 0;
}

/* Decrypts one block. */
static int DESEDEDecryptBlock(void *ctx, void *out, void *in)
{
    DES_EDE(ctx, out, in);
    return 0;
}

/* Stands in the method table for what this method cannot do (encrypt): returns 9. */
static int DESEDEDecryptRestart(void)
{
    return 9;
}

/* Returns the block length, 8 bytes. */
static int DESEDEDecryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 8;
    return 0;
}
