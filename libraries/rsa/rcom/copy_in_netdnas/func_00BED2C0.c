// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BED2C0.c */
/* netdnas: allocates a block the pool owns and copies data into it. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BED2C0.c func_00BED2C0
s32 B_MemoryPoolAllocAndCopy(BsafeMemoryPool *pool, void **data, const void *source, u32 size) {
    s32 status = B_MemoryPoolAlloc(pool, data, size);

    if (status) {
        return status;
    }
    T_memcpy(*data, source, size);
    return 0;
}
