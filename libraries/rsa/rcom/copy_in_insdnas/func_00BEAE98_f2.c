// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BEAE98_f2.c */
/* insdnas: decodes one element and requires its type to be the expected one. File 2's insdnas copy of netdnas's
   code. */

#include "rcom/netdnas_bsafe.h"

/* likely: ASN_DecodeAny (high; the same C as netdnas's ASN_DecodeAny builds these bytes; that copy has the name) */
// src: PES6 src/overlays/https/func_00BEAE98.c func_00BEAE98
s32 func_006BA958(u32 type, const u8 *data, u32 len, ITEM *out) {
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
