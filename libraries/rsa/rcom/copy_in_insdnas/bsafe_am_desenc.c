// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_am_desenc.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_desenc.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_desenc.c
/*
 * AM_DES_ENCRYPT: the DES encryption method.
 */
#include "rcom/descore.h"

/* Returns the size of the context, 128 bytes. */
static int DESEncryptQuery(unsigned int *contextLen)
{
    *contextLen = 128;
    return 0;
}

/* Builds the key schedule for encryption. */
static int DESEncryptSetup(DES_LONG *ctx, DES_LONG *key)
{
    DESEncryptInit(ctx, key);
    return 0;
}

/* Encrypts one block. */
static int DESEncryptBlock(DES_LONG *ctx, DES_LONG *out, DES_LONG *in)
{
    DES(ctx, out, in);
    return 0;
}

/* Stands in the method table for what this method cannot do (decrypt): returns 9. */
static int DESEncryptRestart(void)
{
    return 9;
}

/* Returns the block length, 8 bytes. */
static int DESEncryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 8;
    return 0;
}
