// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BED318.c */
/* netdnas: hands an allocated block to the pool; when that fails the block is cleared and freed. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BED318.c func_00BED318
s32 B_MemoryPoolAdoptData(BsafeMemoryPool *pool, void **data, u32 size) {
    s32 status = B_MemoryPoolAdoptHelper(pool, *data, size, 0);

    if (!status) {
        return 0;
    }
    T_memset(*data, 0, size);
    T_free(*data);
    *data = 0;
    return status;
}
