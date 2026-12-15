// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > rcom_f2.c */
/* netdnas, File 2 only: functions of the RSA RCOM library that the library list does not link. The bodies are the library's
   own; the #defines below stand for this overlay's names. */

#define ASN_DecodeAny f2_func_00709488
#define B_MemoryPoolAdoptData f2_func_0070B908
#define B_MemoryPoolAlloc f2_func_0070B838
#define B_MemoryPoolAllocAndCopy func_0070B8B0
#define _A_DecodeType func_00709CF8
#define T_free func_007143C0

#include "rcom/asn.h"
#include "rcom/bsafe.h"
#include "rcom/umempool.h"

// src: OPENBN ref/rcom-1.1.0 ASN_DecodeAny
/* Decodes one element and checks that its identifier is `type`; out gets the contents. */
int ASN_DecodeAny(unsigned int type, unsigned char *data, unsigned int len, ITEM *out)
{
    unsigned int recognized;
    unsigned int decodedType;
    unsigned int extraCount;
    int status;

    status = _A_DecodeType(&recognized, &decodedType, &extraCount, out, data, len);
    if (status != 0)
        return status;
    if (decodedType != type)
        goto bad;
    if (recognized == 0) {
bad:
        return BER_ERR_INPUT_DATA;
    }
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolAllocAndCopy
int B_MemoryPoolAllocAndCopy(BsafeMemoryPool *pool, void **outPtr, const void *src, unsigned int size)
{
    int status = B_MemoryPoolAlloc(pool, outPtr, size);
    if (status != 0)
        return status;
    T_memcpy(*outPtr, src, size);
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolAdoptData
/* Adopts the block without a destructor; if the pool cannot grow, the block is cleared and freed here. */
int B_MemoryPoolAdoptData(BsafeMemoryPool *pool, void **pData, unsigned int size)
{
    int status;

    status = B_MemoryPoolAdoptHelper(pool, *pData, size, 0);
    if (status != 0) {
        T_memset(*pData, 0, size);
        T_free(*pData);
        *pData = 0;
        return status;
    }
    return 0;
}
