// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_ai_rc2.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_rc2.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_rc2.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940

/*
 * The algorithm info type RC2 (AI_RC2, AIT_RC2AddInfo).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

/* Returns the algorithm info type RC2. */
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
