// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE8CE8_f2.c */
/* insdnas: reads an unsigned INTEGER of at most four bytes from a BER element. File 2's insdnas copy of netdnas's
   code. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006B8868(const BER_ELEMENT *item, ITEM *out); /* BERDecodeUnsignedInt, held by netdnas's copy */

/* likely: BERDecodeUint4 (high; the same C as netdnas's BERDecodeUint4 builds these bytes; that copy has the name) */
// src: PES6 src/overlays/https/func_00BE8CE8.c func_00BE8CE8
s32 func_006B87A8(const BER_ELEMENT *item, u32 *out) {
    u8 data[4];
    ITEM buffer;
    s32 status;

    buffer.data = data;
    buffer.len = sizeof(data);
    status = func_006B8868(item, &buffer);
    if (status) {
        return status;
    }
    *out = ((u32)data[0] << 24) + ((u32)data[1] << 16) + ((u32)data[2] << 8) + data[3];
    return 0;
}
