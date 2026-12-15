// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_am_desedeenc.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_desedeenc.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_desedeenc.c
/*
 * AM_DES_EDE_ENCRYPT: the triple DES (EDE) encryption method. The context holds three key
 * schedules of 32 words; the key is three 8-byte DES keys.
 */
#include "rcom/descore.h"
#include "rcom/desimpl.h"

/* Returns the size of the context, 384 bytes. */
static int DESEDEEncryptQuery(unsigned int *contextLen)
{
    *contextLen = 384;
    return 0;
}

/* Builds the three key schedules in the order that encrypts: first key, second, third. */
static int DESEDEEncryptSetup(DES_LONG *ctx, DES_LONG *key)
{
    DESEncryptInit(ctx, key);
    DESDecryptInit(ctx + 32, key + 2);
    DESEncryptInit(ctx + 64, key + 4);
    return 0;
}

/* Encrypts one block. */
static int DESEDEEncryptBlock(void *ctx, void *out, void *in)
{
    DES_EDE(ctx, out, in);
    return 0;
}

/* Stands in the method table for what this method cannot do (decrypt): returns 9. */
static int DESEDEEncryptRestart(void)
{
    return 9;
}

/* Returns the block length, 8 bytes. */
static int DESEDEEncryptBlockLen(void *ctx, unsigned int *blockLen)
{
    *blockLen = 8;
    return 0;
}
