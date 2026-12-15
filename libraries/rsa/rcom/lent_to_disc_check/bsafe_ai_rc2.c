// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > lent to disc check > bsafe_ai_rc2.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_rc2.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_rc2.c
/*
 * The algorithm info type RC2 (AI_RC2, AIT_RC2AddInfo).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

extern B_AlgorithmInfoTypeVTable bsafe_ai_rc2_V_TABLE;
extern B_AlgorithmInfoType AIT_RC2;

int AI_RC2(void **info)
{
    *info = &AIT_RC2;
    return 0;
}

/* RC2: one bound on header[0] (the key size in bytes); the 4-byte entry is a copy of the field. */
int AIT_RC2AddInfo(void *key, BsafeInfoCache *cache, unsigned int *header)
{
    unsigned int *entry;
    int status;
    if (header[0] >= 1025)
        return BE_ALGORITHM_INFO;
    status = B_MemoryPoolAlloc(&cache->pool, (void **)&entry, 4);
    if (status != 0)
        return status;
    *entry = header[0];
    return B_InfoCacheAddInfo(cache, key, entry);
}
