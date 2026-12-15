// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BECE80_f2.c */
/* insdnas: adds a made info to a key's cache under its info type. File 2's insdnas copy of netdnas's code. */

#include "rcom/netdnas_bsafe.h"

/* likely: B_InfoCacheAddInfo (high; the same C as netdnas's B_InfoCacheAddInfo builds these bytes; that copy has
   the name) */
// src: PES6 src/overlays/https/func_00BECE80.c func_00BECE80
s32 func_006BC940(BsafeInfoCache *cache, const void *key, void *value) {
    s32 status =
        B_MemoryPoolRealloc(&cache->pool, (void **)&cache->items, (cache->itemCount + 1) * sizeof(BsafeCacheItem));

    if (status) {
        return status;
    }
    cache->items[cache->itemCount].key = key;
    cache->items[cache->itemCount].value = value;
    ++cache->itemCount;
    return 0;
}
