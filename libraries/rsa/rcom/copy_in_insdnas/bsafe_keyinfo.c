// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_keyinfo.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_keyinfo.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_keyinfo.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940

/*
 * B_KeySetInfo, B_KeyGetInfo and B_KeyAddItemInfo: the info of a key object, through its key info
 * type.
 */
#include "rcom/bsafe.h"
#include "rcom/bsafe_kitype.h"

/* Adds the first info to a key object; BE_KEY_ALREADY_SET when it has one. */
int B_KeySetInfo(BsafeKeyObj *key, B_KeyInfoType *infoType, void *info)
{
    if (key == 0)
        return BE_KEY_OBJ;
    if (key->cache.itemCount != 0)
        return BE_KEY_ALREADY_SET;
    return (*infoType->AddInfo)(key, info);
}

/* Returns the key's info of a type: from the cache, or made by the type's MakeInfo and then cached. */
int B_KeyGetInfo(BsafeKeyObj *key, void **info, B_KeyInfoType *infoType)
{
    int status;
    if (key == 0)
        return BE_KEY_OBJ;
    if (key->cache.itemCount == 0)
        return BE_KEY_NOT_SET;
    status = B_InfoCacheFindInfo(&key->cache, info, infoType);
    if (status == 0)
        return 0;
    status = (*infoType->MakeInfo)(info, key);
    if (status != 0)
        return status;
    return B_InfoCacheAddInfo(&key->cache, infoType, *info);
}

/* Stores {data, len} in the key's cache as a generic item (KITItem); the data is not copied. */
int B_KeyAddItemInfo(BsafeKeyObj *key, unsigned char *data, unsigned int len)
{
    ITEM *item;
    int status = B_MemoryPoolAlloc(&key->cache.pool, (void **)&item, 8);
    if (status != 0)
        return status;
    item->data = data;
    item->len = len;
    return B_InfoCacheAddInfo(&key->cache, &KITItem, item);
}

/* Returns the number of significant bits of a big-endian integer of len bytes; 0 when every byte is zero. */
int B_IntegerBits(const unsigned char *data, unsigned int len)
{
    unsigned int i;
    unsigned int bits;
    unsigned int mask;
    unsigned char byte;

    for (i = 0; i < len && data[i] == 0; i++)
        ;
    if (i == len)
        return 0;
    byte = data[i++];
    bits = 8;
    for (mask = 0x80; (byte & mask) == 0; mask >>= 1)
        bits--;
    return (len - i) * 8 + bits;
}
