// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE8B08_f2.c */
/* insdnas: reads an unsigned INTEGER of at most two bytes from a BER element. File 2's insdnas copy of netdnas's
   code. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006B8868(const BER_ELEMENT *item, ITEM *out); /* BERDecodeUnsignedInt, held by netdnas's copy */

/* likely: BERDecodeUint2 (high; the same C as netdnas's BERDecodeUint2 builds these bytes; that copy has the name) */
// src: PES6 src/overlays/https/func_00BE8B08.c func_00BE8B08
s32 func_006B85C8(const BER_ELEMENT *item, u16 *out) {
    ITEM buffer;
    u8 data[2];
    s32 status;

    buffer.data = data;
    buffer.len = sizeof(data);
    status = func_006B8868(item, &buffer);
    if (status) {
        return status;
    }
    *out = ((u16)data[0] << 8) | data[1];
    return 0;
}
