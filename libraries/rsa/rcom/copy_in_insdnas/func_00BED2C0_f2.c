// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BED2C0_f2.c */
/* insdnas: allocates a block the pool owns and copies data into it. File 2's insdnas copy of netdnas's code. */

#include "rcom/netdnas_bsafe.h"

/* likely: B_MemoryPoolAllocAndCopy (high; the same C as netdnas's B_MemoryPoolAllocAndCopy builds these bytes; that
   copy has the name) */
// src: PES6 src/overlays/https/func_00BED2C0.c func_00BED2C0
s32 func_006BCD80(BsafeMemoryPool *pool, void **data, const void *source, u32 size) {
    s32 status = B_MemoryPoolAlloc(pool, data, size);

    if (status) {
        return status;
    }
    T_memcpy(*data, source, size);
    return 0;
}
