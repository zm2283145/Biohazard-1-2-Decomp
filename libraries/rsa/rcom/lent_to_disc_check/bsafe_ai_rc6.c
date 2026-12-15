// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > lent to disc check > bsafe_ai_rc6.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_rc6.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_rc6.c
/*
 * The algorithm info type RC6 (AI_RC6, AIT_RC6AddInfo).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

extern B_AlgorithmInfoTypeVTable bsafe_ai_rc6_V_TABLE;
extern B_AlgorithmInfoType AIT_RC6;

int AI_RC6(void **info)
{
    *info = &AIT_RC6;
    return 0;
}

/* RC6: header[0] must be 20; the 8-byte entry holds the size. */
int AIT_RC6AddInfo(void *key, BsafeInfoCache *cache, unsigned int *header)
{
    unsigned int size = header[0];
    void *entry;
    int status;
    if (size != 20)
        return BE_WRONG_ALGORITHM_INFO;
    status = B_MemoryPoolAlloc(&cache->pool, &entry, 8);
    if (status != 0)
        return status;
    *(unsigned int *)entry = size;
    return B_InfoCacheAddInfo(cache, key, entry);
}
