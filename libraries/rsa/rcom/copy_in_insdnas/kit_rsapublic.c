// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > kit_rsapublic.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (kit_rsapublic.c). */

// src: OPENBN ref/rcom-1.1.0/kit_rsapublic.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940
#define B_KeyGetInfo func_006BCA88

/*
 * KIT_RSAPublic: the key info type of an RSA public key; its MakeInfo takes the modulus and the
 * public exponent of a multi-prime private key.
 */

#include "rcom/aglobal.h"
#include "rcom/bsafe_kitype.h"
#include "rcom/bsafe.h"

extern B_KeyInfoType KIT_RSAPublic;

/* Hands out the key info type. */
int KI_RSAPublic(void **info)
{
    *info = &KIT_RSAPublic;
    return 1;
}

/* Copies the modulus and the public exponent into the key object. */
int KIT_RSAPublicAddInfo(void *ctx, void *header)
{
    void *buf;
    ITEM layout[2];
    ITEM *items[2];
    int status;

    status = B_MemoryPoolAlloc(ctx, &buf, sizeof(A_RSA_KEY));
    if (status != 0)
        return status;

    items[0] = &layout[0];
    items[1] = &layout[1];
    status = AllocAndCopyIntegerItems(buf, header, &layout[0], items, 2, ctx);
    if (status != 0)
        return status;

    return B_InfoCacheAddInfo(ctx, &KIT_RSAPublic, buf);
}

/* Makes the public key from the modulus and the public exponent of a multi-prime private key. */
int KIT_RSAPublicMakeInfo(void **out, void *key)
{
    KitMpKey *data;
    A_RSA_KEY *dst;
    int status = B_KeyGetInfo(key, (void **)&data, &KIT_PKCS_RSAMultiPrimePrivate);
    if (status != 0)
        return status;
    status = B_MemoryPoolAlloc(key, out, sizeof(A_RSA_KEY));
    if (status != 0)
        return status;
    dst = *out;
    dst->modulus.data = data->n.data;
    dst->modulus.len = data->n.len;
    dst->exponent.data = data->e.data;
    dst->exponent.len = data->e.len;
    return 0;
}
