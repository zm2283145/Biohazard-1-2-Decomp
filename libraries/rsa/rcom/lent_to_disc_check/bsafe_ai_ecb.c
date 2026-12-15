// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > lent to disc check > bsafe_ai_ecb.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_ecb.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_ecb.c
/*
 * The algorithm info type ECB (AI_ECB, AIT4ByteAddInfo).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

static int AIT4ByteAddInfo(void *key, void *cache, const void *src);

extern B_AlgorithmInfoTypeVTable bsafe_ai_ecb_V_TABLE;
extern B_AlgorithmInfoType AIT_ECB;

int AI_ECB(void **info)
{
    *info = &AIT_ECB;
    return 0;
}

/* A generic 4-byte AddInfo: copies the 4 bytes of src into the pool and registers them under key. */
static int AIT4ByteAddInfo(void *key, void *cache, const void *src)
{
    void *entry;
    int status;

    status = B_MemoryPoolAlloc(cache, &entry, 4);
    if (status != 0)
        return status;
    T_memcpy(entry, src, 4);
    return B_InfoCacheAddInfo(cache, key, entry);
}
