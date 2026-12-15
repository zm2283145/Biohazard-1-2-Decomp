// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE8D50_f2.c */
/* insdnas: DER-encodes a 32-bit value as an unsigned INTEGER; nothing is added without a value. File 2's insdnas
   copy of netdnas's code. */

#include "rcom/netdnas_bsafe.h"

/* likely: DEREncodeUint4 (high; the same C as netdnas's DEREncodeUint4 builds these bytes; that copy has the name) */
// src: PES6 src/overlays/https/func_00BE8D50.c func_00BE8D50
s32 func_006B8810(AsnEncodeCtx *ctx, u32 tag, u8 *tagBytes, const u32 *value) {
    ITEM buffer;
    u8 data[4];
    u32 number;

    if (!value) {
        return 0;
    }
    number = *value;
    data[3] = number;
    number >>= 8;
    data[2] = number;
    number >>= 8;
    data[1] = number;
    number >>= 8;
    data[0] = number;
    buffer.data = data;
    buffer.len = sizeof(data);
    return DEREncodeUnsignedInt(ctx, tag, tagBytes, &buffer);
}
