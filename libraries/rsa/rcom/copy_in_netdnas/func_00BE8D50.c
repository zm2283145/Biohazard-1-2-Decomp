// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BE8D50.c */
/* netdnas: DER-encodes a 32-bit value as an unsigned INTEGER; nothing is added without a value. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BE8D50.c func_00BE8D50
s32 DEREncodeUint4(AsnEncodeCtx *ctx, u32 tag, u8 *tagBytes, const u32 *value) {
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
