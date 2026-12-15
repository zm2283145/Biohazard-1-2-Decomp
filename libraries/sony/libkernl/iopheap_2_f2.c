// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > iopheap_2_f2.c */
/* Sony's kernel library (libkernl): the memory of the sound processor.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/sony/libkernl/iopheap.c. */
#include "sdk/sif.h"
#define IH_QUERY_MEM_SIZE 5
#define IH_QUERY_MAX_FREE 6
#define IH_QUERY_TOTAL_FREE 7
#define IH_QUERY_BLOCK_TOP 8

extern int _bind;
extern sceSifClientData cd;
extern unsigned int rdata[16];
extern unsigned int sdata[16];

/* The size of the sound processor's memory. 0 before the heap server is bound, 0xFFFFFFFF when the call fails. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifQueryMemSize
unsigned int sceSifQueryMemSize(void) {
    if (_bind < 0) {
        return 0;
    }
    if (sceSifCallRpc(&cd, IH_QUERY_MEM_SIZE, 0, 0, 0, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}

/* The largest free block. 0 before the heap server is bound, 0xFFFFFFFF when the call fails. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifQueryMaxFreeMemSize
unsigned int sceSifQueryMaxFreeMemSize(void) {
    if (_bind < 0) {
        return 0;
    }
    if (sceSifCallRpc(&cd, IH_QUERY_MAX_FREE, 0, 0, 0, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}

/* All the free memory together. 0 before the heap server is bound, 0xFFFFFFFF when the call fails. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifQueryTotalFreeMemSize
unsigned int sceSifQueryTotalFreeMemSize(void) {
    if (_bind < 0) {
        return 0;
    }
    if (sceSifCallRpc(&cd, IH_QUERY_TOTAL_FREE, 0, 0, 0, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}

/* Where the block that holds addr begins. 0 before the heap server is bound, 0xFFFFFFFF when the call fails. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifQueryBlockTopAddress
unsigned int sceSifQueryBlockTopAddress(void *addr) {
    if (_bind < 0) {
        return 0;
    }
    sdata[0] = (unsigned int)addr;
    if (sceSifCallRpc(&cd, IH_QUERY_BLOCK_TOP, 0, sdata, 4, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}
