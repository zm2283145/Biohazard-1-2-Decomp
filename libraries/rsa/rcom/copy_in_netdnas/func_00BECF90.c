// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BECF90.c */
/* netdnas: gives an empty key object its info through the info type. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BECF90.c func_00BECF90
s32 B_KeySetInfo(BsafeKeyObj *key, const B_KeyInfoType *infoType, void *info) {
    if (!key) {
        return BE_KEY_OBJ;
    }
    if (key->cache.itemCount) {
        return BE_KEY_ALREADY_SET;
    }
    return infoType->AddInfo(key, info);
}
