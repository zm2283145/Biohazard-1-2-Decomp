// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > rcom_extra.c */
/* netdnas: the RSA RCOM library's RSA padding set-up, algorithm and key objects, ASN.1 decoding, BER and DER
   converters, memory pool and modular exponentiation. The bodies are the library's own; the #defines below give this overlay's
   names. */

#define AHChooseEncryptDecryptInit func_00712F80
#define AHChooseEncryptEncryptInit func_00712F30
#define AHChooseEncryptGetBlockLen func_00712EF0
#define AH_RSAEncryptionDecryptInit func_00713C90
#define AH_RSAEncryptionEncryptInit func_00713C30
#define AH_RSAEncryptionInitCommon func_00714020
#define ASN_AddElement func_00716500
#define ASN_Decode func_00719EC0
#define ASN_DecodeFromStream func_0071B9B8
#define ASN_DecodeFromStreamX func_0071BA48
#define ASN_DecodeX func_00719F30
#define ASN_EncodeAnyAlloc func_0071ADC0
#define ASN_FlushStreamConstructor func_0071B818
#define ASN_FlushStreamDestructor func_0071B858
#define ASN_GetSubTemplate func_00716740
#define BERDecodeGeneralizedTime func_007180E8
#define BERDecodeSequence func_00718410
#define BERDecodeUTCTime func_00718050
#define BERDecodeUint func_00717C98
#define B_AlgorithmCheckType func_0071BD68
#define B_AlgorithmCheckTypeAndInitFlag func_0071BD90
#define B_AlgorithmDestructor func_0071BD18
#define B_AlgorithmGetInfo func_0071BEA0
#define B_AlgorithmSetInfo func_0071BDD0
#define B_DestroyAlgorithmObject func_007153A0
#define B_DestroyKeyObject func_007230D0
#define B_ExtendedErrorDestructor func_00715340
#define B_GetAlgorithmInfo func_00715460
#define B_GetKeyInfo func_007231A8
#define B_MemoryPoolDestructor func_0071C270
#define B_MemoryPoolFindAllocedObject func_0071C6B0
#define B_SetAlgorithmInfo func_007153F0
#define B_SetKeyInfo func_00723138
#define CMP_AbsDifference func_00720968
#define CMP_Add func_0071C840
#define CMP_AddInPlace func_007209F8
#define CMP_BitLengthOfCMPInt func_0071CD90
#define CMP_Compare func_0071C7B0
#define CMP_ComputeGCD func_007200A0
#define CMP_ComputeMontCoeff func_0071EC20
#define CMP_ComputeWindowTable func_0071E0D0
#define CMP_Constructor func_0071E398
#define CMP_Destructor func_0071E3A8
#define CMP_ModExp func_0071D500
#define CMP_ModExpCRT func_0071DAC8
#define CMP_ModExpMultiPrimeCRT func_0071DB60
#define CMP_ModExpPrecomp1 func_0071D658
#define CMP_ModExpSpecialExponent func_0071DF38
#define CMP_ModularReduce func_0071F568
#define CMP_Move func_0071C740
#define CMP_Multiply func_0071F0B0
#define CMP_Subtract func_0071CAB8
#define CMP_SubtractSigned func_00720CE0
#define CMP_SwapContents func_0071C700
#define CMP_UpdateCoefficients func_00720850
#define CheckSurrender func_007286F0
#define DEREncodeBool func_00718948
#define DEREncodeChar func_007188D8
#define DEREncodeFull func_00718198
#define DEREncodeGeneralizedTime func_00718128
#define DEREncodeItem func_00717828
#define DEREncodeSequence func_00718440
#define DEREncodeUTCTime func_00718078
#define DEREncodeUint func_00717D20
#define KeyWrapCheck func_00723218
#define _A_DecodeElement func_00719FE0
#define _A_GetElementEntryCount func_00716868
#define ber_decode_gentime_body func_00719520
#define ber_decode_utctime_body func_00718BF8
#define ber_time_apply_offset func_00719A88
#define bsafe_alg_bsafeAlgObjTag D_007596B8
#define bsafe_key_bsafeKeyObjTag D_0075AA00
#define der_encode_gentime_body func_00719210
#define der_encode_utctime_body func_00718990

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define T_free func_007143C0
#define T_malloc func_00714330
#define func_00720968 func_0070FE70
#define func_00719A88 f2_func_00708F90
#define func_0071BDD0 func_0070B2D8
#define ASN_DecodeAny f2_func_00709488
#define AlgorithmWrapCheck f2_func_00704C00
#define B_KeyGetInfo func_0070B5B8
#define B_KeySetInfo func_0070B580
#define B_MemoryPoolAdoptData f2_func_0070B908
#define B_MemoryPoolAlloc f2_func_0070B838
#define B_MemoryPoolRealloc f2_func_0070BA88
#define D_007596B8 f2_D_007454B8
#define D_0075AA00 f2_D_007467A0
#define RandomAlgorithmCheck f2_func_00704C38
#define T_realloc func_00714350
#define func_00712EF0 func_00702628
#define func_00712F30 func_00702668
#define func_00712F80 func_007026B8
#define func_00715340 func_00704A78
#define func_00716868 f2_func_00705D70
#define func_00718990 f2_func_00707E98
#define func_00718BF8 f2_func_00708100
#define func_00719520 f2_func_00708A28
#define func_00719FE0 f2_func_007094E8
#define func_0071ADC0 func_0070A2C8
#define func_0071B858 func_0070AD60
#define func_0071BD18 func_0070B220
#define func_0071BEA0 func_0070B3A8
#define func_0071C270 func_0070B778
#define func_0071C6B0 func_0070BBB8
#define func_0071C700 func_0070BC08
#define func_0071C740 func_0070BC48
#define func_0071C7B0 func_0070BCB8
#define func_0071CAB8 func_0070BFC0
#define func_0071CD90 func_0070C298
#define func_0071D658 f2_func_0070CB60
#define func_0071DF38 f2_func_0070D440
#define func_0071E398 func_0070D8A0
#define func_0071E3A8 func_0070D8B0
#define func_0071EC20 func_0070E128
#define func_0071F0B0 func_0070E5B8
#define func_0071F568 f2_func_0070EA70
#define func_007209F8 func_0070FF00
#define func_00720CE0 func_007101E8
#endif

#include "rcom/ah.h"
#include "rcom/asn.h"
#include "rcom/berder.h"
#include "rcom/bsafe.h"
#include "rcom/bsafe_aitype.h"
#include "rcom/bsafe_kitype.h"
#include "rcom/checksurrender.h"
#include "rcom/cmp.h"
#include "rcom/umempool.h"

int AH_RSAEncryptionInitCommon(AH_RSAEncryption *this_, int isEncrypt);
/* A decoded time (BERDecodeUTCTime, BERDecodeGeneralizedTime): the fields of the date, the
 * seconds, the microseconds and the time zone offset in minutes (cleared once applied). */
typedef struct BerTime {
    unsigned short year;
    unsigned short month;
    unsigned short day;
    unsigned short hour;
    unsigned short min;
    unsigned short sec;
    unsigned int usec;
    short tzmin;
} BerTime;
int der_encode_utctime_body(unsigned char *buf, unsigned int *outlen,
                                   unsigned int value);
int ber_decode_utctime_body(int *out, const unsigned char *data,
                                   unsigned int len);
int der_encode_gentime_body(unsigned char *buf, unsigned int *outlen,
                                   BerTime *in);
int ber_decode_gentime_body(BerTime *out, const unsigned char *data,
                                   unsigned int len);
int ber_time_apply_offset(BerTime *t);
/* The tag AlgorithmWrapCheck checks in an algorithm object. */
extern void *bsafe_alg_bsafeAlgObjTag;
/* The tag KeyWrapCheck checks in a key object. */
extern void *bsafe_key_bsafeKeyObjTag;

// src: OPENBN ref/rcom-1.1.0 AH_RSAEncryptionEncryptInit
int AH_RSAEncryptionEncryptInit(AH_RSAEncryption *this_, void *key, void *chooser, void *surrender)
{
    int status;
    int (*overrideFn)();

    this_->base.base.base.extError->methodOverride = 0;
    status = AHChooseEncryptEncryptInit(&this_->base, key, chooser, surrender);
    if (status != 0)
        return status;
    overrideFn = this_->base.base.base.extError->methodOverride;
    if (overrideFn != 0)
        this_->rsaMethods->pad = overrideFn;
    return AH_RSAEncryptionInitCommon(this_, 1);
}

// src: OPENBN ref/rcom-1.1.0 AH_RSAEncryptionDecryptInit
int AH_RSAEncryptionDecryptInit(AH_RSAEncryption *this_, void *key, void *chooser, void *surrender)
{
    int status;
    int (*overrideFn)();

    this_->base.base.base.extError->methodOverride = 0;
    status = AHChooseEncryptDecryptInit(&this_->base, key, chooser, surrender);
    if (status != 0)
        return status;
    overrideFn = this_->base.base.base.extError->methodOverride;
    if (overrideFn != 0)
        this_->rsaMethods->unpad = overrideFn;
    return AH_RSAEncryptionInitCommon(this_, 0);
}

// src: OPENBN ref/rcom-1.1.0 AH_RSAEncryptionInitCommon
/* Sizes the input buffer for the block length of the chosen algorithm: to encrypt, the block
 * minus the 11 bytes of PKCS #1 padding. */
int AH_RSAEncryptionInitCommon(AH_RSAEncryption *this_, int isEncrypt)
{
    unsigned int blockLen;
    int status;
    void *newBuf;

    status = AHChooseEncryptGetBlockLen(&this_->base, &blockLen);
    if (status != 0)
        return status;
    if (blockLen < 12)
        return BE_NOT_SUPPORTED;
    this_->accumCapacity = isEncrypt ? (blockLen - 11) : blockLen;
    this_->accumUsed = 0;
    T_memset(this_->accumBuffer, 0, this_->accumAllocSize);
    newBuf = T_realloc(this_->accumBuffer, blockLen);
    this_->accumBuffer = newBuf;
    if (newBuf == 0) {
        this_->accumAllocSize = 0;
        return BE_ALLOC;
    }
    this_->accumAllocSize = blockLen;
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 B_DestroyAlgorithmObject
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

// src: OPENBN ref/rcom-1.1.0 B_SetAlgorithmInfo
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

// src: OPENBN ref/rcom-1.1.0 B_GetAlgorithmInfo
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

// src: OPENBN ref/rcom-1.1.0 AlgorithmWrapCheck
int AlgorithmWrapCheck(BsafeAlgorithmObj *obj)
{
    int status;
    if (obj != 0) {
        if (obj->selfCheck == obj) {
            if (obj->selfCheck->tag == &bsafe_alg_bsafeAlgObjTag) {
                status = 0;
                goto done;
            }
        }
    }
    status = BE_ALGORITHM_OBJ;
done:
    return status;
}

// src: OPENBN ref/rcom-1.1.0 RandomAlgorithmCheck
int RandomAlgorithmCheck(BsafeAlgorithmObj *randomAlg)
{
    int status;
    if (randomAlg == 0)
        return 0;
    status = AlgorithmWrapCheck(randomAlg);
    return status == 0 ? 0 : BE_RANDOM_OBJ;
}

// src: OPENBN ref/rcom-1.1.0 ASN_GetSubTemplate
/* Finds the first top-level entry of the template whose tag is `tag`; *out gets the entry or 0. */
void ASN_GetSubTemplate(AsnTemplateEntry *tmpl, int tag, AsnTemplateEntry **out)
{
    int count;
    unsigned int i;

    _A_GetElementEntryCount(&count, tmpl);
    i = 0;
    if (count == 0)
        goto notfound;
    do {
        if (tmpl[i].valueIndex == tag) {
            *out = &tmpl[i];
            return;
        }
        i++;
    } while (i < (unsigned int)count);
notfound:
    *out = 0;
}

// src: OPENBN ref/rcom-1.1.0 DEREncodeItem
/* DEREncode*: the encoding side. Each takes (ctx, tag, tagBytes, value) and hands the contents to
 * ASN_AddElement. */
int DEREncodeItem(void *ctx, unsigned int tag, unsigned char *tagBytes, ITEM *in)
{
    if (in == 0 || in->data == 0)
        return 0;
    return ASN_AddElement(ctx, tag, tagBytes, in->data, in->len);
}

// src: OPENBN ref/rcom-1.1.0 BERDecodeUint
int BERDecodeUint(BER_ELEMENT *item, unsigned int *out)
{
    ITEM octets;
    unsigned char buf[4];
    int status;
    unsigned int i;

    octets.data = buf;
    octets.len = 4;
    status = BERDecodeUnsignedInt(item, &octets);
    if (status != 0)
        return status;
    *out = 0;
    for (i = 0; i < 4; i++)
        *out = *out | (buf[i] << (24 - i * 8));
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 DEREncodeUint
int DEREncodeUint(void *ctx, unsigned int tag, unsigned char *tagBytes, unsigned int *v)
{
    ITEM octets;
    unsigned char buf[4];
    unsigned int i;

    if (v == 0)
        return 0;
    for (i = 0; i < 4; i++)
        buf[i] = *v >> (24 - i * 8);
    octets.data = buf;
    octets.len = 4;
    return DEREncodeUnsignedInt(ctx, tag, tagBytes, &octets);
}

// src: OPENBN ref/rcom-1.1.0 BERDecodeUTCTime
int BERDecodeUTCTime(BER_ELEMENT *item, void *out)
{
    return ber_decode_utctime_body((int *)out, item->data, item->len);
}

// src: OPENBN ref/rcom-1.1.0 DEREncodeUTCTime
int DEREncodeUTCTime(void *ctx, unsigned int tag, unsigned char *tagBytes, ITEM *in)
{
    unsigned char buf[32];
    unsigned int len;
    int status;
    if (in == 0)
        return 0;
    status = der_encode_utctime_body(buf, &len, (unsigned int)in->data);
    if (status != 0)
        return status;
    return ASN_AddElement(ctx, tag, tagBytes, buf, len);
}

// src: OPENBN ref/rcom-1.1.0 BERDecodeGeneralizedTime
int BERDecodeGeneralizedTime(BER_ELEMENT *item, void *out)
{
    if (item->len == 0 || item->data == 0)
        return BER_ERR_DATA;
    return ber_decode_gentime_body((BerTime *)out, item->data,
                                   item->len);
}

// src: OPENBN ref/rcom-1.1.0 DEREncodeGeneralizedTime
int DEREncodeGeneralizedTime(void *ctx, unsigned int tag, unsigned char *tagBytes, ITEM *in)
{
    unsigned char buf[32];
    unsigned int len;
    int status;
    if (in == 0)
        return 0;
    status = der_encode_gentime_body(buf, &len, (BerTime *)in);
    if (status != 0)
        return status;
    return ASN_AddElement(ctx, tag, tagBytes, buf, len);
}

// src: OPENBN ref/rcom-1.1.0 DEREncodeFull
int DEREncodeFull(void *ctx, unsigned int tag, unsigned char *tagBytes, ITEM *in)
{
    return ASN_AddElement(ctx, 256, tagBytes, in->data, in->len);
}

// src: OPENBN ref/rcom-1.1.0 BERDecodeSequence
int BERDecodeSequence(BER_ELEMENT *item, ITEM *out)
{
    return ASN_EncodeAnyAlloc(48, item->data, item->len, &out->data, &out->len);
}

// src: OPENBN ref/rcom-1.1.0 DEREncodeSequence
int DEREncodeSequence(void *ctx, unsigned int tag, unsigned char *tagBytes, ITEM *in)
{
    ITEM local;
    int status;
    if (in == 0 || in->data == 0)
        return 0;
    status = ASN_DecodeAny(48, in->data, in->len, &local);
    if (status != 0)
        return status;
    return ASN_AddElement(ctx, tag, tagBytes, local.data, local.len);
}

// src: OPENBN ref/rcom-1.1.0 DEREncodeChar
int DEREncodeChar(void *ctx, unsigned int tag, unsigned char *tagBytes, char *data)
{
    if (data == 0 || *data == 0)
        return 0;
    return ASN_AddElement(ctx, tag, tagBytes, data, 1);
}

// src: OPENBN ref/rcom-1.1.0 DEREncodeBool
int DEREncodeBool(void *ctx, unsigned int tag, unsigned char *tagBytes, int *data)
{
    unsigned char b;
    if (data == 0)
        return 0;
    if (*data != 0)
        b = 0xff;
    else
        b = 0;
    return ASN_AddElement(ctx, tag, tagBytes, &b, 1);
}

// src: OPENBN ref/rcom-1.1.0 der_encode_gentime_body
/* Serializes a BerTime as GeneralizedTime "YYYYMMDDhhmmss[.ffffff]Z", without the trailing zeros
 * of the fraction. */
int der_encode_gentime_body(unsigned char *buf, unsigned int *outlen,
                                   BerTime *in)
{
    int status;
    unsigned int len;

    T_memset(buf, 0, 26);
    status = ber_time_apply_offset(in);
    if (status != 0)
        return status;
    buf[0] = in->year / 1000 + '0';
    buf[1] = in->year % 1000 / 100 + '0';
    buf[2] = in->year % 100 / 10 + '0';
    buf[3] = in->year % 10 + '0';
    buf[4] = in->month / 10 + '0';
    buf[5] = in->month % 10 + '0';
    buf[6] = in->day / 10 + '0';
    buf[7] = in->day % 10 + '0';
    buf[8] = in->hour / 10 + '0';
    buf[9] = in->hour % 10 + '0';
    buf[10] = in->min / 10 + '0';
    buf[11] = in->min % 10 + '0';
    buf[12] = in->sec / 10 + '0';
    buf[13] = in->sec % 10 + '0';
    len = 14;
    if (in->usec != 0) {
        buf[14] = '.';
        buf[15] = in->usec / 100000 + '0';
        buf[16] = in->usec % 100000 / 10000 + '0';
        buf[17] = in->usec % 10000 / 1000 + '0';
        buf[18] = in->usec % 1000 / 100 + '0';
        buf[19] = in->usec % 100 / 10 + '0';
        buf[20] = in->usec % 10 + '0';
        len = 21;
        while (buf[len - 1] == '0')
            len--;
    }
    buf[len++] = 'Z';
    *outlen = len;
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 ASN_Decode
/* Decodes data/len with template e into values; *outVal, when not 0, gets the length of the
 * encoding. */
int ASN_Decode(AsnTemplateEntry *e, void *info, unsigned char *data, unsigned int len, void *outVal,
               void *values)
{
    unsigned int elemLen;
    char *name;
    int status;

    name = 0;
    status = _A_DecodeElement(e, info, data, len, 0, &elemLen, values, &name);
    if (name != 0)
        T_free(name);
    if (status != 0)
        return status;
    if (outVal != 0)
        *(unsigned int *)outVal = elemLen;
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 ASN_DecodeX
/* As ASN_Decode, but the name of the field that failed is returned in *out. */
int ASN_DecodeX(AsnTemplateEntry *e, void *info, unsigned char *data, unsigned int len, void *outVal,
                void *values, char **out)
{
    unsigned int elemLen;
    int status;

    status = _A_DecodeElement(e, info, data, len, 0, &elemLen, values, out);
    if (status != 0)
        return status;
    if (outVal != 0)
        *(unsigned int *)outVal = elemLen;
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 ASN_DecodeFromStream
/* As ASN_Decode, but the input comes from a source through a flush stream. The X variant returns
 * the name of the field that failed in *name; the other one frees it. */
int ASN_DecodeFromStream(AsnTemplateEntry *e, void *info, AsnStreamSource *source, void *values)
{
    AsnStream ctx;
    unsigned int elemLen;
    char *name;
    int status;

    name = 0;
    ASN_FlushStreamConstructor(&ctx, source);
    status = _A_DecodeElement(e, info, 0, 0, &ctx, &elemLen, values, &name);
    if (name != 0)
        T_free(name);
    ASN_FlushStreamDestructor(&ctx);
    return status;
}

// src: OPENBN ref/rcom-1.1.0 ASN_DecodeFromStreamX
int ASN_DecodeFromStreamX(AsnTemplateEntry *e, void *info, AsnStreamSource *source, void *values, char **name)
{
    AsnStream ctx;
    unsigned int elemLen;
    int status;

    ASN_FlushStreamConstructor(&ctx, source);
    status = _A_DecodeElement(e, info, 0, 0, &ctx, &elemLen, values, name);
    ASN_FlushStreamDestructor(&ctx);
    return status;
}

// src: OPENBN ref/rcom-1.1.0 B_AlgorithmCheckType
int B_AlgorithmCheckType(BsafeAlgorithmObj *obj, void *expectedTag)
{
    BsafeAlgSub *sub = obj->sub;
    if (sub == 0)
        return BE_ALGORITHM_NOT_SET;
    return ((void *)sub->base.destroy == expectedTag) ? 0 : BE_ALG_OPERATION_UNKNOWN;
}

// src: OPENBN ref/rcom-1.1.0 B_AlgorithmCheckTypeAndInitFlag
int B_AlgorithmCheckTypeAndInitFlag(BsafeAlgorithmObj *obj, void *expectedTag)
{
    int status = B_AlgorithmCheckType(obj, expectedTag);
    if (status != 0)
        return status;
    return (obj->flags & 1) ? 0 : BE_ALGORITHM_NOT_INITIALIZED;
}

// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolAlloc
int B_MemoryPoolAlloc(BsafeMemoryPool *pool, void **outPtr, unsigned int size)
{
    void *p = T_malloc(size);
    *outPtr = p;
    if (p == 0)
        return BE_ALLOC;
    return B_MemoryPoolAdoptData(pool, outPtr, size);
}

// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolRealloc
int B_MemoryPoolRealloc(BsafeMemoryPool *pool, void **pData, unsigned int newSize)
{
    BsafePoolEntry *entry = B_MemoryPoolFindAllocedObject(pool, *pData);
    void *newPtr = T_realloc(*pData, newSize);
    *pData = newPtr;
    if (newPtr == 0) {
        if (entry != 0)
            entry->dataPtr = 0;
        return BE_ALLOC;
    }
    if (entry == 0)
        return B_MemoryPoolAdoptData(pool, pData, newSize);
    entry->dataPtr = newPtr;
    entry->size = newSize;
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 CMP_ModExp
/* The windowed modular exponentiation: checks base < mod, shortcuts the small exponents, computes
 * the Montgomery coefficient and the window table, then CMP_ModExpPrecomp1; the table is wiped and
 * freed. */
int CMP_ModExp(CMPInt *base, CMPInt *e, CMPInt *mod, CMPInt *out, void *ctx)
{
    unsigned long n0;
    int wbits;
    void *table;
    int tableLen;
    int extra;
    int ebits;
    int rc;

    tableLen = 0;
    extra = 0;
    table = 0;

    do {
        if ((rc = CheckSurrender(ctx)) != 0)
            break;
        if (CMP_Compare(base, mod) >= 0) {
            rc = 0x108;
            break;
        }
        ebits = CMP_BitLengthOfCMPInt(e);
        if (ebits < 2)
            return CMP_ModExpSpecialExponent(base, e, mod, out, ebits, ctx);
        if ((rc = CMP_ComputeMontCoeff(mod, &n0)) != 0)
            break;
        if ((rc = CMP_ComputeWindowTable(e, &wbits, (unsigned int **)&table,
                                         &tableLen, &extra)) != 0)
            break;
        rc = CMP_ModExpPrecomp1(base, (unsigned int *)table, tableLen, wbits,
                                extra, mod, n0, out, ctx);
    } while (0);

    if (table != 0) {
        T_memset(table, 0, tableLen * 4);
        T_free(table);
    }
    return rc;
}

// src: OPENBN ref/rcom-1.1.0 CMP_ModExpCRT
/* Two-prime RSA CRT exponentiation, through the multi-prime routine with two-element arrays. */
int CMP_ModExpCRT(CMPInt *out, CMPInt *p, CMPInt *q, CMPInt *dp, CMPInt *dq,
                  CMPInt *coeff, CMPInt *base, void *ctx)
{
    CMPInt primes[2];
    CMPInt exps[2];

    primes[0] = *p;
    primes[1] = *q;
    exps[0] = *dp;
    exps[1] = *dq;
    return CMP_ModExpMultiPrimeCRT(out, 2, primes, exps, coeff, base, ctx);
}

// src: OPENBN ref/rcom-1.1.0 CMP_ModExpMultiPrimeCRT
/* Multi-prime RSA CRT exponentiation, recombined with Garner's algorithm. The two leading primes and
 * exponents are swapped on entry and back on exit. r[] holds the residues, r[0] being *out. The
 * results of the multiply and add into r[0] are tested but not kept in rc: an error there returns
 * 0. */
int CMP_ModExpMultiPrimeCRT(CMPInt *base, int nprimes, CMPInt *primes,
                            CMPInt *exps, CMPInt *coeff, CMPInt *out, void *ctx)
{
    CMPInt B;
    CMPInt A;
    int sign;
    CMPInt **r;
    int i;
    int rc;

    CMP_Constructor(&A);
    CMP_Constructor(&B);
    CMP_SwapContents(primes, primes + 1);
    r = 0;
    CMP_SwapContents(exps, exps + 1);

    do {
        if ((rc = CheckSurrender(ctx)) != 0)
            break;
        r = (CMPInt **)T_malloc(nprimes * 4);
        if (r == 0) {
            rc = 0x100;
            break;
        }
        T_memset(r, 0, nprimes * 4);
        for (i = 0; i < nprimes; i++) {
            if (i == 0) {
                r[0] = out;
            } else {
                r[i] = (CMPInt *)T_malloc(sizeof(CMPInt));
                if (r[i] == 0) {
                    rc = 0x100;
                    break;
                }
                CMP_Constructor(r[i]);
            }
            if ((rc = CMP_ModularReduce(base, &primes[i], &A)) != 0)
                break;
            if ((rc = CMP_ModExp(&A, &exps[i], &primes[i], r[i], ctx)) != 0)
                break;
        }
        if (rc != 0)
            break;
        if ((rc = CMP_Move(primes, &B)) != 0)
            break;
        i = 1;
        for (;;) {
            if ((rc = CMP_SubtractSigned(r[i], 1, r[0], 1, &A, &sign)) != 0)
                break;
            if (sign < 0) {
                if (CMP_Compare(&primes[i], &A) >= 0) {
                    if ((rc = CMP_Subtract(&primes[i], &A, r[i])) != 0)
                        break;
                } else {
                    if ((rc = CMP_ModularReduce(&A, &primes[i], r[i])) != 0)
                        break;
                    if ((rc = CMP_Subtract(&primes[i], r[i], &A)) != 0)
                        break;
                    CMP_SwapContents(&A, r[i]);
                }
            } else {
                CMP_SwapContents(&A, r[i]);
            }
            if ((rc = CMP_Multiply(r[i], &coeff[i - 1], &A)) != 0)
                break;
            if ((rc = CMP_ModularReduce(&A, &primes[i], r[i])) != 0)
                break;
            if (CMP_Multiply(&B, r[i], &A) != 0)
                break;
            if (CMP_AddInPlace(&A, r[0]) != 0)
                break;
            if (i >= nprimes - 1)
                break;
            if ((rc = CMP_Multiply(&B, &primes[i], &A)) != 0)
                break;
            if ((rc = CMP_SwapContents(&B, &A)) != 0)
                break;
            i++;
        }
    } while (0);

    if (r != 0) {
        for (i = 1; i < nprimes; i++) {
            if (r[i] != 0) {
                CMP_Destructor(r[i]);
                T_free(r[i]);
            }
        }
        T_free(r);
    }
    CMP_Destructor(&A);
    CMP_Destructor(&B);
    CMP_SwapContents(primes, primes + 1);
    CMP_SwapContents(exps, exps + 1);
    return rc;
}

// src: OPENBN ref/rcom-1.1.0 CMP_ComputeGCD
/* gcd(a, b) into *out by Euclid, rotating A, out and B through the arguments of
 * CMP_ModularReduce. `state` tells which of the three holds the gcd when the loop stops; 3 means
 * that it never ran (an operand was zero): error 0x10A. */
int CMP_ComputeGCD(CMPInt *a, CMPInt *b, CMPInt *out)
{
    CMPInt A;
    CMPInt B;
    int state;
    int rc;

    CMP_Constructor(&A);
    CMP_Constructor(&B);

    do {
        if (CMP_Compare(a, b) >= 0) {
            if ((rc = CMP_Move(a, &A)) != 0)
                break;
            if ((rc = CMP_Move(b, out)) != 0)
                break;
        } else {
            if ((rc = CMP_Move(b, &A)) != 0)
                break;
            if ((rc = CMP_Move(a, out)) != 0)
                break;
        }
        state = 3;
        while (out->value[out->length - 1] != 0) {
            if ((rc = CMP_ModularReduce(&A, out, &B)) != 0)
                break;
            state = 0;
            if (B.value[B.length - 1] == 0)
                break;
            if ((rc = CMP_ModularReduce(out, &B, &A)) != 0)
                break;
            state = 2;
            if (A.value[A.length - 1] == 0)
                break;
            if ((rc = CMP_ModularReduce(&B, &A, out)) != 0)
                break;
            state = 1;
        }
        if (rc != 0)
            break;
        switch (state) {
        case 1:
            rc = CMP_Move(&A, out);
            break;
        case 2:
            rc = CMP_Move(&B, out);
            break;
        case 3:
            if (A.value[A.length - 1] != 0)
                rc = CMP_Move(&A, out);
            else
                rc = 0x10A;
            break;
        }
    } while (0);

    CMP_Destructor(&A);
    CMP_Destructor(&B);
    return rc;
}

// src: OPENBN ref/rcom-1.1.0 CMP_UpdateCoefficients
/* One step of the coefficient recurrence: (A, B) <- (B, A - q * B) on the signed pairs (A, signA)
 * and (B, signB), T and C as scratch: an add when the signs differ, an absolute difference when they
 * agree. The return of CMP_AbsDifference is not checked. */
int CMP_UpdateCoefficients(CMPInt *A, CMPInt *B, CMPInt *q, int *signA,
                           int *signB, CMPInt *C, CMPInt *T)
{
    int sign;
    int oldSignA;
    int rc;

    oldSignA = *signA;
    *signA = *signB;
    do {
        if ((rc = CMP_Multiply(q, T, B)) != 0)
            break;
        if (*signB != oldSignA) {
            if ((rc = CMP_Add(C, B, A)) != 0)
                break;
            *signB = -*signB;
        } else {
            /* match: compared with rc (still 0 here), not with the constant 0 */
            if (CMP_AbsDifference(C, B, &sign, A) != rc)
                break;
            *signB = *signB * sign;
        }
        if ((rc = CMP_Move(T, C)) != 0)
            break;
        rc = CMP_Move(A, T);
    } while (0);
    return rc;
}

// src: OPENBN ref/rcom-1.1.0 B_DestroyKeyObject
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

// src: OPENBN ref/rcom-1.1.0 B_SetKeyInfo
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

// src: OPENBN ref/rcom-1.1.0 B_GetKeyInfo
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

// src: OPENBN ref/rcom-1.1.0 KeyWrapCheck
int KeyWrapCheck(BsafeKeyObj *key)
{
    int status;
    if (key == 0)
        return 0;
    if (key->selfCheck == key) {
        if (key->tag == &bsafe_key_bsafeKeyObjTag) {
            status = 0;
            goto done;
        }
    }
    status = BE_KEY_OBJ;
done:
    return status;
}
