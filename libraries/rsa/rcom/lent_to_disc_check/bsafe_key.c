// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > lent to disc check > bsafe_key.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_key.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_key.c
/*
 * The key object of BSAFE: creating, destroying and checking it, and B_SetKeyInfo/B_GetKeyInfo.
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_kitype.h"

/* The key info type of a generic {data, len} item; its address is the cache key. */

/* The tag KeyWrapCheck checks in a key object. */
extern void *bsafe_key_bsafeKeyObjTag;

int B_CreateKeyObject(BsafeKeyObj **outKey)
{
    BsafeKeyObj *key = T_malloc(sizeof(BsafeKeyObj));
    *outKey = key;
    if (key == 0)
        return BE_ALLOC;
    B_InfoCacheConstructor(&key->cache);
    B_ExtendedErrorConstructor(&key->extError);
    key->tag = &bsafe_key_bsafeKeyObjTag;
    key->selfCheck = key;
    return 0;
}

void B_GetKeyExtendedErrorInfo(BsafeKeyObj *key, int *errorData, void **errorCode)
{
    BsafeExtendedError *ee = &key->extError;
    errorData[1] = ee->resizeCtx.size;
    errorData[0] = (int)ee->resizeCtx.dataPtr;
    *errorCode = (void *)key->extError.errorCode;
}

void B_DestroyKeyObject(BsafeKeyObj **pKey)
{
    BsafeKeyObj *key = *pKey;
    if (key != 0) {
        int status = KeyWrapCheck(key);
        if (status != 0) {
            *pKey = 0;
            return;
        }
        key->selfCheck = 0;
        B_ExtendedErrorDestructor(&key->extError);
        B_MemoryPoolDestructor(&key->cache.pool);
        T_free(key);
        *pKey = 0;
    }
}

int B_SetKeyInfo(BsafeKeyObj *key, BsafeInfoChooser chooser, void *info)
{
    void *typeId;
    int status = KeyWrapCheck(key);
    if (status != 0)
        return status;
    if (chooser(&typeId) == 0)
        return BE_ALG_OPERATION_UNKNOWN;
    return B_KeySetInfo(key, typeId, info);
}

int B_GetKeyInfo(void *info, BsafeKeyObj *key, BsafeInfoChooser chooser)
{
    void *typeId;
    int status = KeyWrapCheck(key);
    if (status != 0)
        return status;
    if (chooser(&typeId) == 0)
        return BE_ALG_OPERATION_UNKNOWN;
    return B_KeyGetInfo(key, info, typeId);
}

int KeyWrapCheck(BsafeKeyObj *key)
{
    if (key == 0)
        return 0;
    if (key->selfCheck == key) {
        if (key->tag == &bsafe_key_bsafeKeyObjTag)
            goto success;
    }
    return BE_KEY_OBJ;
success:
    return 0;
}
