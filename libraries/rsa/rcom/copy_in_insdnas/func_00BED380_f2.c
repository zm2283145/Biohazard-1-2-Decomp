// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BED380_f2.c */
/* insdnas: records a block and its destructor in a pool, growing the pool's list ten entries at a time. File 2's
   insdnas copy of netdnas's code. */

#include "rcom/netdnas_bsafe.h"

extern void func_006C8E58(void *p); /* T_free, held by netdnas's copy */

/* likely: B_MemoryPoolAdoptHelper (high; the same C as netdnas's B_MemoryPoolAdoptHelper builds these bytes; that
   copy has the name) */
// src: PES6 src/overlays/https/func_00BED380.c func_00BED380
s32 func_006BCE40(BsafeMemoryPool *pool, void *data, u32 size, void (*destructor)(void *)) {
    BsafePoolEntry *entries;
    u32 capacity;

    if (pool->capacity < pool->count + 1) {
        capacity = pool->count + 10;
        entries = T_malloc(capacity * sizeof(*entries));
        if (!entries) {
            return BE_ALLOC;
        }
        T_memcpy(entries, pool->entries, pool->count * sizeof(*entries));
        func_006C8E58(pool->entries);
        pool->entries = entries;
        pool->capacity = capacity;
    }
    pool->entries[pool->count].data = data;
    pool->entries[pool->count].size = size;
    pool->entries[pool->count++].destructor = destructor;
    return 0;
}
