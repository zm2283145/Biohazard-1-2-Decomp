// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BED380.c */
/* netdnas: records a block and its destructor in a pool, growing the pool's list ten entries at a time. */

#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define T_free func_007143C0
#define T_malloc func_00714330
#endif

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BED380.c func_00BED380
s32 B_MemoryPoolAdoptHelper(BsafeMemoryPool *pool, void *data, u32 size, void (*destructor)(void *)) {
    BsafePoolEntry *entries;
    u32 capacity;

    if (pool->capacity < pool->count + 1) {
        capacity = pool->count + 10;
        entries = T_malloc(capacity * sizeof(*entries));
        if (!entries) {
            return BE_ALLOC;
        }
        T_memcpy(entries, pool->entries, pool->count * sizeof(*entries));
        T_free(pool->entries);
        pool->entries = entries;
        pool->capacity = capacity;
    }
    pool->entries[pool->count].data = data;
    pool->entries[pool->count].size = size;
    pool->entries[pool->count++].destructor = destructor;
    return 0;
}
