// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BE8DA8.c */
/* netdnas: copies a BER element's unsigned INTEGER to the end of a fixed buffer, padding it with zeros on the left. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BE8DA8.c func_00BE8DA8
s32 BERDecodeUnsignedInt(const BER_ELEMENT *item, ITEM *out) {
    ITEM bytes;
    u32 padding;
    s32 status = BERDecodeUnsignedIntPointer(item, &bytes);

    if (status) {
        return status;
    }
    if (bytes.len > out->len) {
        return BER_ERR_INPUT_DATA;
    }
    padding = out->len - bytes.len;
    T_memset(out->data, 0, padding);
    T_memcpy(out->data + padding, bytes.data, bytes.len);
    return 0;
}
