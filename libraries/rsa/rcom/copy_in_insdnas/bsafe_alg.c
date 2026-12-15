// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_alg.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_alg.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_alg.c
/*
 * Algorithm objects of BSAFE: creating and destroying them, their information and checks.
 */
#include "rcom/bsafe.h"

/* The tag AlgorithmWrapCheck checks in an algorithm object. */
extern void *bsafe_alg_bsafeAlgObjTag;

/* Allocates an empty algorithm object, marked as valid; BE_ALLOC when memory runs out. */
int B_CreateAlgorithmObject(BsafeAlgorithmObj **outObj)
{
    BsafeAlgorithmObj *obj = T_malloc(sizeof(BsafeAlgorithmObj));
    *outObj = obj;
    if (obj == 0)
        return BE_ALLOC;
    B_AlgorithmConstructor(obj);
    obj->tag = &bsafe_alg_bsafeAlgObjTag;
    obj->selfCheck = obj;
    return 0;
}

/* Returns the extended error of an algorithm object: errorData gets the pointer and length of its data. */
void B_GetExtendedErrorInfo(BsafeAlgorithmObj *obj, int *errorData, void **errorCode)
{
    BsafeExtendedError *ee = &obj->extError;
    errorData[1] = ee->resizeCtx.size;
    errorData[0] = (int)ee->resizeCtx.dataPtr;
    *errorCode = (void *)obj->extError.errorCode;
}

/* Frees the data of an extended error. */
void B_ExtendedErrorDestructor(BsafeExtendedError *ee)
{
    if (ee != 0) {
        ResizeContextDestructor(&ee->resizeCtx);
    }
}

/* Sets an extended error to no error. */
void B_ExtendedErrorConstructor(BsafeExtendedError *ee)
{
    ResizeContextConstructor(&ee->resizeCtx);
    ee->errorCode = 0;
}

/* Destroys an algorithm object and sets the caller's pointer to 0; an invalid object is left alone. */
void B_DestroyAlgorithmObject(BsafeAlgorithmObj **pObj)
{
    BsafeAlgorithmObj *obj = *pObj;
    int status = AlgorithmWrapCheck(obj);
    if (status != 0) {
        *pObj = 0;
        return;
    }
    obj->selfCheck = 0;
    B_AlgorithmDestructor(obj);
    T_free(obj);
    *pObj = 0;
}

/* Gives an algorithm object its algorithm and parameters, by the info type that infoType returns. */
int B_SetAlgorithmInfo(BsafeAlgorithmObj *obj, BsafeInfoChooser infoType, void *info)
{
    void *typeId;
    int status = AlgorithmWrapCheck(obj);
    if (status != 0)
        return status;
    if (infoType(&typeId) != 0)
        return BE_KEY_OPERATION_UNKNOWN;
    return B_AlgorithmSetInfo(obj, typeId, info);
}

/* Returns an algorithm object's info of the type that infoType returns. */
int B_GetAlgorithmInfo(void *info, BsafeAlgorithmObj *obj, BsafeInfoChooser infoType)
{
    void *typeId;
    int status = AlgorithmWrapCheck(obj);
    if (status != 0)
        return status;
    if (infoType(&typeId) != 0)
        return BE_KEY_OPERATION_UNKNOWN;
    return B_AlgorithmGetInfo(obj, info, typeId);
}

/* Checks that obj is an algorithm object, by its tag and its pointer to itself. */
int AlgorithmWrapCheck(BsafeAlgorithmObj *obj)
{
    if (obj != 0 && obj->selfCheck == obj && obj->tag == &bsafe_alg_bsafeAlgObjTag)
        return 0;
    return BE_ALGORITHM_OBJ;
}

/* As AlgorithmWrapCheck for an optional random generator: 0 is allowed, and the error is BE_RANDOM_OBJ. */
int RandomAlgorithmCheck(BsafeAlgorithmObj *randomAlg)
{
    int status;
    if (randomAlg == 0)
        return 0;
    status = AlgorithmWrapCheck(randomAlg);
    return status == 0 ? 0 : BE_RANDOM_OBJ;
}
