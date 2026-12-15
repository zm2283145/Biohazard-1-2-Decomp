// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > keyinfo_ber.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (keyinfo_ber.c). */

// src: OPENBN ref/rcom-1.1.0/keyinfo_ber.c
/*
 * The BER encoding of the key info structures: Decode/Encode PublicKeyInfo (SubjectPublicKeyInfo)
 * and PrivateKeyInfo (PKCS #8). The value arrays start at index 1.
 */

#include "rcom/asn.h"
#include "rcom/berder.h"
#include "rcom/bsafe.h"

/* The templates of SubjectPublicKeyInfo and PrivateKeyInfo, and the version of PrivateKeyInfo
 * (an INTEGER handled as a UINT2), 0. */
extern AsnTemplateEntry keyinfo_ber_PublicKeyInfoTemplate[];
extern AsnTemplateEntry keyinfo_ber_PrivateKeyInfoTemplate[];
extern unsigned short keyinfo_ber_PrivateKeyInfoVersion;

/* Decodes a SubjectPublicKeyInfo: the algorithm, its parameters and the key bytes, which must fill whole bytes. */
int DecodePublicKeyInfo(void *algorithmOid, void *algorithmParams, ITEM *out, ITEM *in)
{
    BerBitString val;
    void *values[4];
    int status;

    T_memset(values, 0, 16);
    values[1] = algorithmOid;
    values[2] = algorithmParams;
    values[3] = &val;
    status = _A_BSafeError(ASN_Decode(keyinfo_ber_PublicKeyInfoTemplate, 0,
                                      in->data, in->len, 0, values));
    if (status != 0)
        return status;
    if (val.unused != 0)
        return BE_INPUT_DATA;
    out->data = val.data;
    out->len = val.len;
    return 0;
}

/* Decodes a PrivateKeyInfo: the algorithm, its parameters and the key bytes. */
int DecodePrivateKeyInfo(void *algorithmOid, void *algorithmParams, void *privateKey, ITEM *in)
{
    void *values[5];

    T_memset(values, 0, 20);
    values[1] = &keyinfo_ber_PrivateKeyInfoVersion;
    values[2] = algorithmOid;
    values[3] = algorithmParams;
    values[4] = privateKey;
    return _A_BSafeError(ASN_Decode(keyinfo_ber_PrivateKeyInfoTemplate, 0,
                                    in->data, in->len, 0, values));
}

/* Encodes a SubjectPublicKeyInfo into a new buffer. */
int EncodePublicKeyInfoAlloc(void *out, void *algorithmOid, void *algorithmParams, ITEM *in)
{
    BerBitString val;
    void *values[4];

    T_memset(values, 0, 16);
    values[1] = algorithmOid;
    values[2] = algorithmParams;
    val.unused = 0;
    values[3] = &val;
    val.data = in->data;
    val.len = in->len;
    return _A_BSafeError(ASN_EncodeAlloc(keyinfo_ber_PublicKeyInfoTemplate, 0, values, out));
}

/* Encodes a PrivateKeyInfo into a new buffer. */
int EncodePrivateKeyInfoAlloc(void *out, void *algorithmOid, void *algorithmParams, void *privateKey)
{
    void *values[5];

    T_memset(values, 0, 20);
    values[1] = &keyinfo_ber_PrivateKeyInfoVersion;
    values[2] = algorithmOid;
    values[3] = algorithmParams;
    values[4] = privateKey;
    return _A_BSafeError(ASN_EncodeAlloc(keyinfo_ber_PrivateKeyInfoTemplate, 0, values, out));
}
