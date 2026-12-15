// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_am_rsa.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_am_rsa.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_am_rsa.c
/*
 * AM_RSA_ENCRYPT and AM_RSA_DECRYPT: the PKCS RSA methods, one table for both.
 */
#include "rcom/bsafe.h"
#include "rcom/alg.h"
#include "rcom/bsafe_kitype.h"

/* Returns the size of the context, 64 bytes; 7 for a key of more than 2048 bits. */
static int PKCSRSAQuery(unsigned int *contextLen, ITEM *key)
{
    if (A_IntegerBits(key->data, key->len) > 2048)
        return 7;
    *contextLen = 64;
    return 0;
}

/* Sets up the RSA context with the default modular operations. */
static int PKCSRSAInit(ALG_RSAContext *ctx, A_RSA_KEY *info)
{
    A_SetModularOperations(ctx->modOps, 0, 0, 0, 0, 0, 0, 0);
    return ALG_RSAInit(ctx, info);
}

/* Runs the RSA operation on the input. */
static int PKCSRSAUpdate(ALG_RSAContext *ctx, unsigned char *out, unsigned int *outLen, int maxOutLen,
                         const unsigned char *in, unsigned int inLen, void *surrender)
{
    return ALG_RSAUpdate(ctx, out, outLen, maxOutLen, in, inLen, surrender);
}

/* Ends the operation; it has no more output. */
static int PKCSRSAFinal(ALG_RSAContext *ctx, void *out, unsigned int *outLen, void *maxOutLen)
{
    *outLen = 0;
    return ALG_RSAFinal(ctx);
}

/* Returns the output length for an input: rounded up to whole blocks. */
static int PKCSRSAOutputLen(unsigned int *ctx, unsigned int *outLen, unsigned int inLen)
{
    unsigned int blockLen = *ctx;

    if (inLen % blockLen != 0) {
        inLen += blockLen - inLen % blockLen;
        *outLen = inLen;
    } else {
        *outLen = inLen;
    }
    return 0;
}

/* Returns the block length, the first word of the context. */
static int PKCSRSABlockLen(unsigned int *ctx, unsigned int *blockLen)
{
    *blockLen = *ctx;
    return 0;
}

/* Makes the resize context destroy the RSA context when it goes. */
static int PKCSRSASetContextDestructor(BsafePoolEntry *entry)
{
    entry->destructor = (BsafeDestructorFn)ALG_RSAContextDestroy;
    return 0;
}
