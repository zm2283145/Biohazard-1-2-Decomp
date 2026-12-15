// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > kit_8byte.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (kit_8byte.c). */

// src: OPENBN ref/rcom-1.1.0/kit_8byte.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940
#define B_KeyGetInfo func_006BCA88
#define B_MemoryPoolAllocAndCopy func_006BCD80

/*
 * KIT_8Byte: the key info type of an 8-byte key, copied as is.
 */

#include "rcom/aglobal.h"
#include "rcom/bsafe_kitype.h"
#include "rcom/bsafe.h"

extern B_KeyInfoType KIT_8Byte;

/* Hands out the key info type. */
int KI_8Byte(void **info)
{
    *info = &KIT_8Byte;
    return 1;
}

/* Copies the 8 key bytes into the key object. */
int KIT_8ByteAddInfo(void *ctx, void *header)
{
    void *entry;
    int status;

    status = B_MemoryPoolAllocAndCopy(ctx, &entry, header, 8);
    if (status != 0)
        return status;
    status = B_KeyAddItemInfo(ctx, entry, 8);
    if (status != 0)
        return status;
    return B_InfoCacheAddInfo(ctx, &KIT_8Byte, entry);
}

/* Takes the key bytes from a generic item, which must be 8 bytes long. */
int KIT_8ByteMakeInfo(unsigned char **out, void *key)
{
    ITEM *data;
    int status = B_KeyGetInfo(key, (void **)&data, &KITItem);
    if (status != 0)
        return status;
    if (data->len != 8)
        return BE_WRONG_KEY_INFO;
    *out = data->data;
    return 0;
}
