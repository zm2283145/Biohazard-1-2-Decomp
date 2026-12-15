// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BF4EF0.c */
/* netdnas: allocates a block from a memory pool and copies data into it. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BF4EF0.c func_00BF4EF0
s32 U_MemPoolMallocAndCopy(MemPool *pool, u32 size, const void *source, void **out) {
    s32 status = U_MemPoolMalloc(pool, size, out);

    if (status) {
        return status;
    }
    T_memcpy(*out, source, size);
    return 0;
}
