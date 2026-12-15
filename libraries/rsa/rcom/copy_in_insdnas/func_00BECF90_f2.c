// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BECF90_f2.c */
/* insdnas: gives an empty key object its info through the info type. File 2's insdnas copy of netdnas's code. */

#include "rcom/netdnas_bsafe.h"

/* likely: B_KeySetInfo (high; the same C as netdnas's B_KeySetInfo builds these bytes; that copy has the name) */
// src: PES6 src/overlays/https/func_00BECF90.c func_00BECF90
s32 func_006BCA50(BsafeKeyObj *key, const B_KeyInfoType *infoType, void *info) {
    if (!key) {
        return BE_KEY_OBJ;
    }
    if (key->cache.itemCount) {
        return BE_KEY_ALREADY_SET;
    }
    return infoType->AddInfo(key, info);
}
