// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_key.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_key.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_key.c
/*
 * The key object of BSAFE: creating, destroying and checking it, and B_SetKeyInfo/B_GetKeyInfo.
 */
#include "rcom/bsafe.h"

/* The tag KeyWrapCheck checks in a key object. */
extern void *bsafe_key_bsafeKeyObjTag;

/* Allocates an empty key object, marked as valid; BE_ALLOC when memory runs out. */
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

/* Returns the extended error of a key object: errorData gets the pointer and length of its data. */
void B_GetKeyExtendedErrorInfo(BsafeKeyObj *key, int *errorData, void **errorCode)
{
    BsafeExtendedError *ee = &key->extError;
    errorData[1] = ee->resizeCtx.size;
    errorData[0] = (int)ee->resizeCtx.dataPtr;
    *errorCode = (void *)key->extError.errorCode;
}

/* Destroys a key object and sets the caller's pointer to 0; an invalid object is left alone. */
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

/* Gives a key object its key, by the info type that chooser returns. */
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

/* Returns a key object's info of the type that chooser returns. */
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

/* Checks that key is a key object, by its tag and its pointer to itself; 0 is allowed. */
int KeyWrapCheck(BsafeKeyObj *key)
{
    if (key == 0)
        return 0;
    if (key->selfCheck == key && key->tag == &bsafe_key_bsafeKeyObjTag)
        return 0;
    return BE_KEY_OBJ;
}
