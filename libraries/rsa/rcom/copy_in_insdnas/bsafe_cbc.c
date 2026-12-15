// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_cbc.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_cbc.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_cbc.c
/* This overlay's C already defines these under their address names. */
#define T_free func_006C8E58

/*
 * The CBC feedback mode of BSAFE (AM_CBC_ENCRYPT, AM_CBC_DECRYPT). The context is 16 bytes: the
 * reference IV, the current IV (realigned on the reference by CBCFinal), a block of scratch and the
 * IV length. The info is the {data, len} that AIT_CBCAddInfo stores in the cache.
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_amtype.h"
#include "rcom/bsafe_aitype.h"

typedef struct CbcContext {
    void *iv;
    void *ivWork;
    void *block;
    unsigned int len;
} CbcContext;

/* Returns the size of the context, 16 bytes. */
int CBCQuery(unsigned int *contextLen)
{
    *contextLen = 16;
    return 0;
}

/* Allocates the context's three buffers and copies the IV into two of them; 16 when memory runs out. */
int CBCInit(CbcContext *ctx, void *unused, ITEM *info)
{
    unsigned int len = info->len;
    ctx->len = len;
    ctx->iv = T_malloc(len);
    if (ctx->iv == 0)
        return 16;
    ctx->ivWork = T_malloc(len);
    if (ctx->ivWork == 0)
        return 16;
    ctx->block = T_malloc(len);
    if (ctx->block == 0)
        return 16;
    T_memcpy(ctx->iv, info->data, len);
    T_memcpy(ctx->ivWork, info->data, len);
    return 0;
}

/* Encrypts every whole block of the input, each first XORed with the ciphertext block before it. */
static int CBCEncryptUpdate(CbcContext *ctx, A_BlockCipherAlga *ops, void *algCtx,
                            unsigned char *output, unsigned int *outputLen,
                            const unsigned char *input, unsigned int inputLen)
{
    unsigned int blockLen = ctx->len;
    unsigned int words = blockLen >> 2;
    unsigned int total = 0;
    unsigned char *block = (unsigned char *)ctx->block;
    unsigned int i;

    while (inputLen >= blockLen) {
        for (i = 0; i < blockLen; i += 8) {
            unsigned int w0, w1;
            w0 = *(const unsigned int *)(input + i);
            *(unsigned int *)(block + i) = w0;
            w1 = *(const unsigned int *)(input + i + 4);
            *(unsigned int *)(block + i + 4) = w1;
        }
        for (i = 0; i < words; i++)
            ((unsigned int *)block)[i] ^= ((unsigned int *)ctx->ivWork)[i];
        ops->Encrypt(algCtx, block, block);
        for (i = 0; i < words; i++)
            ((unsigned int *)ctx->ivWork)[i] = ((unsigned int *)block)[i];
        for (i = 0; i < blockLen; i += 8) {
            *(unsigned int *)(output + i) = *(const unsigned int *)(block + i);
            *(unsigned int *)(output + i + 4) = *(const unsigned int *)(block + i + 4);
        }
        input += blockLen;
        inputLen -= blockLen;
        output += blockLen;
        total += blockLen;
    }
    *outputLen = total;
    return 0;
}

/* Decrypts every whole block of the input, then XORs each with the ciphertext block before it. */
static int CBCDecryptUpdate(CbcContext *ctx, A_BlockCipherAlga *ops, void *algCtx,
                            unsigned char *output, unsigned int *outputLen,
                            const unsigned char *input, unsigned int inputLen)
{
    unsigned char *block = (unsigned char *)ctx->block;
    unsigned int blockLen = ctx->len;
    unsigned int words = blockLen >> 2;
    unsigned int i;
    unsigned int total = 0;

    while (inputLen >= blockLen) {
        for (i = 0; i < blockLen; i += 8) {
            unsigned int w0, w1;
            w0 = *(const unsigned int *)(input + i);
            *(unsigned int *)(block + i) = w0;
            w1 = *(const unsigned int *)(input + i + 4);
            *(unsigned int *)(block + i + 4) = w1;
        }
        ops->Decrypt(algCtx, block, block);
        for (i = 0; i < words; i++)
            ((unsigned int *)block)[i] ^= ((unsigned int *)ctx->ivWork)[i];
        for (i = 0; i < words; i++)
            ((unsigned int *)ctx->ivWork)[i] = ((const unsigned int *)input)[i];
        for (i = 0; i < blockLen; i += 8) {
            *(unsigned int *)(output + i) = *(const unsigned int *)(block + i);
            *(unsigned int *)(output + i + 4) = *(const unsigned int *)(block + i + 4);
        }
        input += blockLen;
        inputLen -= blockLen;
        output += blockLen;
        total += blockLen;
    }
    *outputLen = total;
    return 0;
}

/* Ends a message: the current IV is the reference IV again. */
int CBCFinal(CbcContext *ctx)
{
    T_memcpy(ctx->ivWork, ctx->iv, ctx->len);
    return 0;
}

/* Returns the block length; 11 when it is 0. */
int CBCGetBlockLen(CbcContext *ctx, unsigned int *blockLen)
{
    unsigned int len = ctx->len;
    *blockLen = len;
    return len ? 0 : 11;
}

static int CBCContextDestructor(CbcContext *ctx);

/* Makes the resize context free the buffers when it goes. */
int CBCSetContextDestructor(BsafePoolEntry *entry)
{
    entry->destructor = (BsafeDestructorFn)CBCContextDestructor;
    return 0;
}

/* Clears and frees the three buffers. */
static int CBCContextDestructor(CbcContext *ctx)
{
    if (ctx == 0)
        return 0;
    if (ctx->block != 0) {
        T_memset(ctx->block, 0, ctx->len);
        T_free(ctx->block);
    }
    if (ctx->iv != 0) {
        T_memset(ctx->iv, 0, ctx->len);
        T_free(ctx->iv);
    }
    if (ctx->ivWork != 0) {
        T_memset(ctx->ivWork, 0, ctx->len);
        T_free(ctx->ivWork);
    }
    return 0;
}

/* Sets a new reference IV of the same length, which CBCFinal makes the current one; 6 for another length. */
int CBCResetIV(CbcContext *ctx, ITEM *info)
{
    if (ctx->len != info->len)
        return 6;
    T_memcpy(ctx->iv, info->data, ctx->len);
    return 0;
}
