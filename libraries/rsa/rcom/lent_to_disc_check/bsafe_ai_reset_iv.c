// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > lent to disc check > bsafe_ai_reset_iv.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_reset_iv.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_reset_iv.c
/*
 * The algorithm info type RESET_IV (AI_RESET_IV, AIT_RESET_IVAddInfo).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"


extern unsigned char AIT_INIT_VECTOR[12];

extern B_AlgorithmInfoTypeVTable bsafe_ai_reset_iv_V_TABLE;
extern B_AlgorithmInfoType AIT_RESET_IV;

int AI_RESET_IV(void **info)
{
    *info = &AIT_RESET_IV;
    return 0;
}

/* Needs flag 8 of the algorithm object (CBC or CFB active); finds the entry registered under
 * AIT_INIT_VECTOR and calls its reset function with the AH object, the data of the entry and the new
 * IV. */
int AIT_RESET_IVAddInfo(void *unused, BsafeAlgorithmObj *obj, void *iv)
{
    AitInitVectorEntry *found;
    int status;
    if (!(obj->flags & 8))
        return BE_ALGORITHM_NOT_SET;
    status = B_InfoCacheFindInfo(&obj->cache, &found, AIT_INIT_VECTOR);
    if (status != 0)
        return status;
    return found->reInitIV(obj->sub, found->params, iv);
}
