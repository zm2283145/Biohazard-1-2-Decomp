// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > lent to disc check > bsafe_ai_cbc_iv8.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai_cbc_iv8.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai_cbc_iv8.c
/*
 * The algorithm info type CBC_IV8 (AI_CBC_IV8, AIT_CBC_IV8AddInfo).
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"

extern B_AlgorithmInfoTypeVTable bsafe_ai_cbc_iv8_V_TABLE;
extern B_AlgorithmInfoType AIT_CBC_IV8;

int AI_CBC_IV8(void **info)
{
    *info = &AIT_CBC_IV8;
    return 0;
}

/* Needs flag 2 of the algorithm object; copies the 8-byte IV into the AH object at +52 and a pointer
 * back to the algorithm object at +48. */
int AIT_CBC_IV8AddInfo(void *unused, BsafeAlgorithmObj *obj, void *iv)
{
    if (!(obj->flags & 2))
        return BE_ALGORITHM_NOT_SET;
    T_memcpy((char *)obj->sub + 52, iv, 8);
    *(BsafeAlgorithmObj **)((char *)obj->sub + 48) = obj;
    return 0;
}
