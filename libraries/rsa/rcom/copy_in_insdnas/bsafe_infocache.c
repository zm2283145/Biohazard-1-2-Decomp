// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_infocache.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_infocache.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_infocache.c
/*
 * The info cache of BSAFE (B_InfoCache*): a memory pool and a {key, value} list searched linearly.
 */
#include "rcom/bsafe.h"

/* Sets up an empty info cache. */
void B_InfoCacheConstructor(BsafeInfoCache *cache)
{
    B_MemoryPoolConstructor(&cache->pool);
    T_memset(&cache->itemCount, 0, 8);
}

/* Adds a {key, value} pair to the list, growing it by one; the keys are not checked for a double. */
int B_InfoCacheAddInfo(BsafeInfoCache *cache, void *key, void *value)
{
    int status = B_MemoryPoolRealloc(&cache->pool, (void **)&cache->items,
                                      (cache->itemCount + 1) * sizeof(BsafeCacheItem));
    if (status != 0)
        return status;
    cache->items[cache->itemCount].key = key;
    cache->items[cache->itemCount].value = value;
    cache->itemCount = cache->itemCount + 1;
    return 0;
}

/* Finds the first value stored under key; BE_NOT_SUPPORTED when there is none. */
int B_InfoCacheFindInfo(BsafeInfoCache *cache, void *outValue, void *key)
{
    unsigned int i;

    for (i = 0; i < cache->itemCount; i++) {
        if (cache->items[i].key == key) {
            *(void **)outValue = cache->items[i].value;
            return 0;
        }
    }
    return BE_NOT_SUPPORTED;
}

/* Empties the cache and frees what its pool owns. */
void B_InfoCacheReset(BsafeInfoCache *cache)
{
    B_MemoryPoolReset(&cache->pool);
    T_memset(&cache->itemCount, 0, 8);
}
