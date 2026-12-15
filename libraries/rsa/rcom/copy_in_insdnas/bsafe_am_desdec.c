// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_am_desdec.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_desdec.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_desdec.c
/*
 * AM_DES_DECRYPT: the DES decryption method.
 */
#include "rcom/descore.h"

/* Returns the size of the context, 128 bytes. */
static int DESDecryptQuery(unsigned int *contextLen)
{
    *contextLen = 128;
    return 0;
}

/* Builds the key schedule for decryption. */
static int DESDecryptSetup(DES_LONG *ctx, DES_LONG *key)
{
    DESDecryptInit(ctx, key);
    return 0;
}

/* Decrypts one block. */
static int DESDecryptBlock(DES_LONG *ctx, DES_LONG *out, DES_LONG *in)
{
    DES(ctx, out, in);
    return 0;
}

/* Stands in the method table for what this method cannot do (encrypt): returns 9. */
static int DESDecryptRestart(void)
{
    return 9;
}

/* Returns the block length, 8 bytes. */
static int DESDecryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 8;
    return 0;
}
