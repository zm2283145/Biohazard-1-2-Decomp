// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_algobj.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_algobj.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_algobj.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940
#define T_free func_006C8E58

/*
 * The algorithm object of BSAFE: constructor, destructor, type checks, SetInfo and GetInfo.
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

/* Sets an algorithm object to empty: no info, no error, no AH object, no flags. */
void B_AlgorithmConstructor(BsafeAlgorithmObj *obj)
{
    B_InfoCacheConstructor(&obj->cache);
    B_ExtendedErrorConstructor(&obj->extError);
    T_memset(&obj->sub, 0, 8);
}

/* Destroys an algorithm object's extended error, its AH object and its infos. */
void B_AlgorithmDestructor(BsafeAlgorithmObj *obj)
{
    BsafeAlgSub *sub;
    B_ExtendedErrorDestructor(&obj->extError);
    sub = obj->sub;
    if (sub != 0) {
        sub->base.destroy(sub);
        T_free(obj->sub);
    }
    B_MemoryPoolDestructor(&obj->cache.pool);
}

/* Checks that the object's algorithm is set and of the class expectedTag. */
int B_AlgorithmCheckType(BsafeAlgorithmObj *obj, void *expectedTag)
{
    BsafeAlgSub *sub = obj->sub;
    if (sub != 0)
        return ((void *)sub->base.destroy == expectedTag) ? 0 : BE_ALG_OPERATION_UNKNOWN;
    return BE_ALGORITHM_NOT_SET;
}

/* As B_AlgorithmCheckType, and that an Init has run. */
int B_AlgorithmCheckTypeAndInitFlag(BsafeAlgorithmObj *obj, void *expectedTag)
{
    int status = B_AlgorithmCheckType(obj, expectedTag);
    if (status != 0)
        return status;
    return (obj->flags & 1) ? 0 : BE_ALGORITHM_NOT_INITIALIZED;
}

/* Once the AH object exists, SetInfo is allowed only for the three run-time info types (the IV of
 * CBC/CFB, the EC accelerator table, RESET_IV), each gated by its flag (2, 4, 8). Then the AddInfo
 * of the info type, and its NewHandler, if any, which builds the AH object. */
int B_AlgorithmSetInfo(BsafeAlgorithmObj *obj, B_AlgorithmInfoType *typeId, void *info)
{
    B_AlgorithmInfoTypeVTable *vtbl;
    int status;
    (void)info;

    if (obj->cache.itemCount != 0) {
        int flags = obj->flags;
        if (flags & 2) {
            if (typeId == &AIT_CBC_IV8)
                goto directSet;
        }
        if (flags & 4) {
            if (typeId == &AIT_ECAcceleratorTable)
                goto directSet;
        }
        if (!(flags & 8) || typeId != &AIT_RESET_IV)
            return BE_ALGORITHM_ALREADY_SET;
    }
directSet:
    status = (*typeId->vTable->AddInfo)(typeId, obj);
    if (status != 0)
        return status;
    vtbl = typeId->vTable;
    {
        int (*newHandler)() = vtbl->NewHandler;
        if (newHandler != 0) {
            BsafeAlgSub *newSub = (BsafeAlgSub *)(*newHandler)(typeId, obj);
            obj->sub = newSub;
            if (newSub == 0)
                return BE_ALLOC;
        }
    }
    return 0;
}

/* Returns the object's info of a type: from the cache, or made by the type's MakeInfo and then cached. */
int B_AlgorithmGetInfo(BsafeAlgorithmObj *obj, void **info, B_AlgorithmInfoType *typeId)
{
    int status;
    B_AlgorithmInfoTypeVTable *vtbl;
    if (obj->cache.itemCount == 0)
        return BE_ALGORITHM_NOT_SET;
    status = B_InfoCacheFindInfo(&obj->cache, info, typeId);
    if (status == 0)
        return 0;
    vtbl = typeId->vTable;
    status = (*vtbl->MakeInfo)(typeId, info, obj);
    if (status != 0)
        return status;
    return B_InfoCacheAddInfo(&obj->cache, typeId, *info);
}
