// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAA6A8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BUF_MEM_append: appends a block to a buffer and returns the new length.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA6A8.c. */

#include "http/types_5.h"
#include "http/ssleay_091b_types.h"

extern s32 BUF_MEM_grow(BUF_MEM *buffer, s32 length);

extern void *memcpy(void *, const void *, u32);

// src: PES6 src/overlays/https/func_00BAA6A8.c func_00BAA6A8
s32 BUF_MEM_append(BUF_MEM *buffer, const void *data, u32 size) {
    s32 previous = buffer->length;
    s32 requested = previous + size;
    s32 result = BUF_MEM_grow(buffer, requested);
    if (result == requested) {
        memcpy(buffer->data + previous, data, size);
    }
    return result;
}
