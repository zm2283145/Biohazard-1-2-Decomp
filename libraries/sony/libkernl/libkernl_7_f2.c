// cc: ee-gcc2.9-991111-01 -O2 -G0 -DSKIP_ASM
/* FILE 2 ONLY | libraries > sony > libkernl > libkernl_7_f2.c */
/* From Digital Devil Saga's decomp (Megami-Decomps/dds-decomp, used with the owner's permission): src/dds1/sdk/libkernl.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define kCopy copy_whole_words_for_kernel_syscall_table_discovery
#include "sdk/sdk_libkernl.h"

/* Copies count bytes as whole words; returns 0. */
// src: DDS src/dds1/sdk/libkernl.c kCopy
s32 kCopy(u32 *dst, const u32 *src, u32 count)  {
    u32 i;

    count >>= 2;
    for (i = 0; i < count; i++) {
        *dst++ = *src++;
    }
    return 0;
}
