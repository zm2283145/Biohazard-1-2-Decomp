// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BECFC8_f2.c */
/* insdnas: returns a key's info of a type, making it and caching it when it is not there yet. File 2's insdnas copy
   of netdnas's code. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006BC940(BsafeInfoCache *cache, const void *key,
                         void *value); /* B_InfoCacheAddInfo, held by netdnas's copy */

/* likely: B_KeyGetInfo (high; the same C as netdnas's B_KeyGetInfo builds these bytes; that copy has the name) */
// src: PES6 src/overlays/https/func_00BECFC8.c func_00BECFC8
s32 func_006BCA88(BsafeKeyObj *key, void **info, const B_KeyInfoType *infoType) {
    s32 status;

    if (!key) {
        return BE_KEY_OBJ;
    }
    if (!key->cache.itemCount) {
        return BE_KEY_NOT_SET;
    }
    status = B_InfoCacheFindInfo(&key->cache, info, infoType);
    if (!status) {
        return 0;
    }
    status = infoType->MakeInfo(info, key);
    if (status) {
        return status;
    }
    return func_006BC940(&key->cache, infoType, *info);
}
