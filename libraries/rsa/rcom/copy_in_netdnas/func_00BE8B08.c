// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BE8B08.c */
/* netdnas: reads an unsigned INTEGER of at most two bytes from a BER element. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BE8B08.c func_00BE8B08
s32 BERDecodeUint2(const BER_ELEMENT *item, u16 *out) {
    ITEM buffer;
    u8 data[2];
    s32 status;

    buffer.data = data;
    buffer.len = sizeof(data);
    status = BERDecodeUnsignedInt(item, &buffer);
    if (status) {
        return status;
    }
    *out = ((u16)data[0] << 8) | data[1];
    return 0;
}
