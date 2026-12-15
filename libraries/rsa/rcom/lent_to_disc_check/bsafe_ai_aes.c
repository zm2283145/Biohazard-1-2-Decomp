// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > lent to disc check > bsafe_ai_aes.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_aes.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_aes.c
/*
 * The algorithm info types of AES in ECB mode (AI_AES_ECB, AI_AES128/192/256_ECB).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"

static int AITECBNewHandler(void *key, BsafeAlgorithmObj *algorithm);

extern B_AlgorithmInfoTypeVTable bsafe_ai_aes_V_TABLE;
extern B_AlgorithmInfoType AIT_AES_ECB;
extern B_AlgorithmInfoType AIT_AES128_ECB;
extern B_AlgorithmInfoType AIT_AES192_ECB;
extern B_AlgorithmInfoType AIT_AES256_ECB;

int AI_AES_ECB(void **info)
{
    *info = &AIT_AES_ECB;
    return 0;
}

int AI_AES128_ECB(void **info)
{
    *info = &AIT_AES128_ECB;
    return 0;
}

int AI_AES192_ECB(void **info)
{
    *info = &AIT_AES192_ECB;
    return 0;
}

int AI_AES256_ECB(void **info)
{
    *info = &AIT_AES256_ECB;
    return 0;
}

/* AES: a 4-byte entry with the block size, 16. */
int AIT_AESAddInfo(void *key, BsafeInfoCache *cache)
{
    void *entry;
    int status = B_MemoryPoolAlloc(&cache->pool, &entry, 4);
    if (status != 0)
        return status;
    *(unsigned int *)entry = 16;
    return B_InfoCacheAddInfo(cache, key, entry);
}


/* Builds an AHFeedbackCipher already bound to the ECB feedback mode (type 3). */
static int AITECBNewHandler(void *key, BsafeAlgorithmObj *algorithm)
{
    void *found;

    if (B_InfoCacheFindInfo(&algorithm->cache, &found, key) != 0)
        return 0;
    return (int)AHFeedbackCipherConstructor(0, &algorithm->extError, key, 0,
                                            &AIT_ECB, found, 0, 3);
}
