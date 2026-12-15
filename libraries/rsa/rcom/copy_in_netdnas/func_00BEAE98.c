// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BEAE98.c */
/* netdnas: decodes one element and requires its type to be the expected one. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BEAE98.c func_00BEAE98
s32 ASN_DecodeAny(u32 type, const u8 *data, u32 len, ITEM *out) {
    u32 recognized, decodedType, extraCount;
    s32 status = _A_DecodeType(&recognized, &decodedType, &extraCount, out, data, len);

    if (status) {
        return status;
    }
    if (decodedType != type || !recognized) {
        return BER_ERR_INPUT_DATA;
    }
    return 0;
}
