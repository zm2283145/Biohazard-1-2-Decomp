#ifdef UPSTREAM_F2_PORT
/* Declarations for RSA's encryption and certificate library (RCOM): the names, record layouts and function lists
   that the code in libraries/rsa shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* netdnas and File 2's insdnas: types and prototypes of the DNAS overlay's RSA crypto engine (BSAFE, the part of RCOM
   that SSLeay does not have) and of the DNAS helpers beside it. Where the code is the same as in open-bn's rcom
   reconstruction (rcom-1.1.0 and src/rcom), functions, types and members take its names; each name's evidence is in the
   symbol lists. Everything else keeps its address name. */
#ifndef NETDNAS_BSAFE_H
#define NETDNAS_BSAFE_H

#include "other/disc_clock.h"
#include "http/types_5.h"

/* BSAFE status codes */
#define BE_ALLOC 0x206
#define BE_KEY_ALREADY_SET 0x20E
#define BE_KEY_NOT_SET 0x211
#define BE_KEY_OBJ 0x212
/* status of the BER and ASN.1 layer */
#define BER_ERR_INPUT_DATA 0x801

typedef struct {
    u8 *data; /* 0x00 */
    u32 len;  /* 0x04 */
} ITEM;       /* 0x08 */

/* the element the BER decoders are given */
typedef struct {
    u8 unk00[0xC]; /* 0x00 */
    ITEM content;  /* 0x0C */
} BER_ELEMENT;     /* only the members these files reach */

typedef struct {
    u8 *data;   /* 0x00 */
    u32 len;    /* 0x04 */
    u32 unused; /* 0x08: unused bits in the last byte */
} BerBitString; /* 0x0C */

typedef struct {
    void *data;                 /* 0x00 */
    u32 size;                   /* 0x04 */
    void (*destructor)(void *); /* 0x08 */
} BsafePoolEntry;               /* 0x0C */

/* the blocks an object owns */
typedef struct {
    u32 count;               /* 0x00 */
    u32 capacity;            /* 0x04 */
    BsafePoolEntry *entries; /* 0x08 */
} BsafeMemoryPool;           /* 0x0C */

typedef struct {
    const void *key; /* 0x00: the info type */
    void *value;     /* 0x04 */
} BsafeCacheItem;    /* 0x08 */

typedef struct {
    BsafeMemoryPool pool;  /* 0x00 */
    u32 itemCount;         /* 0x0C */
    BsafeCacheItem *items; /* 0x10 */
} BsafeInfoCache;          /* 0x14 */

typedef struct {
    BsafeInfoCache cache; /* 0x00: not empty once the key has its info */
} BsafeKeyObj;            /* only the members these files reach */

typedef struct {
    s32 (*AddInfo)(BsafeKeyObj *key, void *info);   /* 0x00 */
    s32 (*MakeInfo)(void **info, BsafeKeyObj *key); /* 0x04 */
} B_KeyInfoType;                                    /* 0x08 */

typedef struct BsafeAlgorithmObj BsafeAlgorithmObj;

/* the algorithm an AHChoose object picked, and that algorithm's state */
typedef struct {
    const void *methods;    /* 0x00 */
    void *tag;              /* 0x04 */
    void *params;           /* 0x08 */
    void *instantiate;      /* 0x0C */
    BsafePoolEntry context; /* 0x10 */
} AlgaChoice;               /* 0x1C */

typedef struct {
    u8 unk00[8]; /* 0x00 */
    s32 (*Update)(void *state, void *out, u32 *outLen, u32 maxOutLen, const void *in, u32 inLen,
                  void *surrender);                                                    /* 0x08 */
    s32 (*Final)(void *state, void *out, u32 *outLen, u32 maxOutLen, void *surrender); /* 0x0C */
} A_PublicKeyAlga; /* only the members these files reach */

typedef struct {
    u8 unk00[0xC]; /* 0x00 */
    s32 (*Update)(void *state, void *blockMethods, void *blockState, void *out, u32 *outLen, const void *in, u32 inLen,
                  void *surrender); /* 0x0C */
} A_FeedbackAlga;                   /* only the members these files reach */

typedef struct {
    u8 unk00[0x10];    /* 0x00 */
    AlgaChoice choice; /* 0x10 */
} AHChooseEncrypt;     /* only the members these files reach */

typedef struct {
    u8 unk00[0xC];     /* 0x00 */
    AlgaChoice choice; /* 0x0C */
} AHChooseFeedback;    /* only the members these files reach */

typedef struct MemPool MemPool;
typedef struct AsnOutStream AsnOutStream;

typedef struct {
    MemPool *pool;         /* 0x00 */
    u32 count;             /* 0x04 */
    u32 capacity;          /* 0x08 */
    void **elements;       /* 0x0C */
    u32 elemSize;          /* 0x10 */
    void *buffer;          /* 0x14 */
    char *encodeFieldName; /* 0x18 */
    AsnOutStream *stream;  /* 0x1C */
} AsnEncodeCtx;            /* 0x20 */

/* a multiprecision integer; this build's words are 64 bits wide */
typedef struct {
    s32 allocated; /* 0x00: words allocated */
    s32 length;    /* 0x04: words in use */
    u64 *value;    /* 0x08: least significant word first */
} CMPInt;          /* 0x0C */

/* the cipher object the DNAS one-shot functions create, run and destroy */
typedef struct DnasCipher DnasCipher;

/* the buffer func_006C5580 and func_006C55A0 pass on */
typedef struct DnasBlockBuffer DnasBlockBuffer;

/* platform layer: the C library behind a zero-length check */
extern void T_memset(void *s, s32 c, u32 n);
extern void T_memcpy(void *dst, const void *src, u32 n);
extern void T_memmove(void *dst, const void *src, u32 n);
extern void *T_malloc(u32 size);
extern void T_free(void *p);

/* running and destroying the cipher objects of the DNAS one-shots, where two of them use the same call */
extern s32 func_0072F338(DnasCipher *cipher, const u8 *input, u8 *output, s32 blocks);
extern s32 func_0072F3F0(DnasCipher *cipher);
extern s32 func_0073F670(DnasCipher *cipher, const u8 *input, u8 *output, s32 blocks);
extern s32 func_0073F728(DnasCipher *cipher);

extern s32 B_MemoryPoolRealloc(BsafeMemoryPool *pool, void **data, u32 size);
extern s32 B_MemoryPoolAlloc(BsafeMemoryPool *pool, void **data, u32 size);
extern s32 B_MemoryPoolAdoptHelper(BsafeMemoryPool *pool, void *data, u32 size, void (*destructor)(void *));
extern s32 B_InfoCacheFindInfo(const BsafeInfoCache *cache, void **value, const void *key);
extern s32 B_InfoCacheAddInfo(BsafeInfoCache *cache, const void *key, void *value);

extern s32 ConvertAlgaeError(s32 status);
extern s32 AlgorithmWrapCheck(BsafeAlgorithmObj *obj);
extern s32 RandomAlgorithmCheck(BsafeAlgorithmObj *randomAlg);
typedef s32 BsafeUpdate(BsafeAlgorithmObj *obj, u8 *output, u32 *outLen, u32 maxOutLen, const u8 *input, u32 inputLen,
                        BsafeAlgorithmObj *randomAlg, void *surrender);
extern BsafeUpdate B_AlgorithmEncryptUpdate, B_AlgorithmDecryptUpdate;

extern s32 BERDecodeUint2(const BER_ELEMENT *item, u16 *out);
extern s32 BERDecodeUnsignedInt(const BER_ELEMENT *item, ITEM *out);
extern s32 BERDecodeUnsignedIntPointer(const BER_ELEMENT *item, ITEM *out);
extern s32 DEREncodeUnsignedInt(AsnEncodeCtx *ctx, u32 tag, u8 *tagBytes, const ITEM *in);
extern s32 _A_DecodeType(u32 *recognized, u32 *decodedType, u32 *extraCount, ITEM *out, const u8 *data, u32 len);

extern s32 U_MemPoolCreate(MemPool **out);
extern s32 U_MemPoolMalloc(MemPool *pool, u32 size, void **out);

/* folds the seven 3-bit fields of a selection word into a schedule with a count in the top nibble */
static inline s32 wordTransformSchedule(s32 selection) {
    s32 count;
    s32 schedule = 0;
    s32 high;
    s32 i;

    high = (selection >> 28) & 15;
    if (high & 7) {
        count = high % 8;
    } else {
        count = 5;
    }
    for (i = 0; i < 7; ++i) {
        s32 shift = i * 4;

        schedule |= ((selection >> shift) & 7) << shift;
    }
    return (schedule & 0x0fffffff) | (count << 28);
}

/* a random seed from the disc drive's clock: day, hour, minute and second */
static inline u32 seedFromDiscClock(const Ps2DiscClock *clock) {
    union {
        u32 value;
        u8 bytes[4];
    } seed;

    seed.bytes[0] = clock->day;
    seed.bytes[1] = clock->hour;
    seed.bytes[2] = clock->minute;
    seed.bytes[3] = clock->second;
    return seed.value;
}

#endif

#else
/* netdnas and File 2's insdnas: types and prototypes of the DNAS overlay's RSA crypto engine (BSAFE, the part of RCOM
   that SSLeay does not have) and of the DNAS helpers beside it. Where the code is the same as in open-bn's rcom
   reconstruction (rcom-1.1.0 and src/rcom), functions, types and members take its names; each name's evidence is in the
   symbol lists. Everything else keeps its address name. */
#ifndef NETDNAS_BSAFE_H
#define NETDNAS_BSAFE_H

#include "other/disc_clock.h"
#include "http/types_5.h"

/* BSAFE status codes */
#define BE_ALLOC 0x206
#define BE_KEY_ALREADY_SET 0x20E
#define BE_KEY_NOT_SET 0x211
#define BE_KEY_OBJ 0x212
/* status of the BER and ASN.1 layer */
#define BER_ERR_INPUT_DATA 0x801

typedef struct {
    u8 *data; /* 0x00 */
    u32 len;  /* 0x04 */
} ITEM;       /* 0x08 */

/* the element the BER decoders are given */
typedef struct {
    u8 unk00[0xC]; /* 0x00 */
    ITEM content;  /* 0x0C */
} BER_ELEMENT;     /* only the members these files reach */

typedef struct {
    u8 *data;   /* 0x00 */
    u32 len;    /* 0x04 */
    u32 unused; /* 0x08: unused bits in the last byte */
} BerBitString; /* 0x0C */

typedef struct {
    void *data;                 /* 0x00 */
    u32 size;                   /* 0x04 */
    void (*destructor)(void *); /* 0x08 */
} BsafePoolEntry;               /* 0x0C */

/* the blocks an object owns */
typedef struct {
    u32 count;               /* 0x00 */
    u32 capacity;            /* 0x04 */
    BsafePoolEntry *entries; /* 0x08 */
} BsafeMemoryPool;           /* 0x0C */

typedef struct {
    const void *key; /* 0x00: the info type */
    void *value;     /* 0x04 */
} BsafeCacheItem;    /* 0x08 */

typedef struct {
    BsafeMemoryPool pool;  /* 0x00 */
    u32 itemCount;         /* 0x0C */
    BsafeCacheItem *items; /* 0x10 */
} BsafeInfoCache;          /* 0x14 */

typedef struct {
    BsafeInfoCache cache; /* 0x00: not empty once the key has its info */
} BsafeKeyObj;            /* only the members these files reach */

typedef struct {
    s32 (*AddInfo)(BsafeKeyObj *key, void *info);   /* 0x00 */
    s32 (*MakeInfo)(void **info, BsafeKeyObj *key); /* 0x04 */
} B_KeyInfoType;                                    /* 0x08 */

typedef struct BsafeAlgorithmObj BsafeAlgorithmObj;

/* the algorithm an AHChoose object picked, and that algorithm's state */
typedef struct {
    const void *methods;    /* 0x00 */
    void *tag;              /* 0x04 */
    void *params;           /* 0x08 */
    void *instantiate;      /* 0x0C */
    BsafePoolEntry context; /* 0x10 */
} AlgaChoice;               /* 0x1C */

typedef struct {
    u8 unk00[8]; /* 0x00 */
    s32 (*Update)(void *state, void *out, u32 *outLen, u32 maxOutLen, const void *in, u32 inLen,
                  void *surrender);                                                    /* 0x08 */
    s32 (*Final)(void *state, void *out, u32 *outLen, u32 maxOutLen, void *surrender); /* 0x0C */
} A_PublicKeyAlga; /* only the members these files reach */

typedef struct {
    u8 unk00[0xC]; /* 0x00 */
    s32 (*Update)(void *state, void *blockMethods, void *blockState, void *out, u32 *outLen, const void *in, u32 inLen,
                  void *surrender); /* 0x0C */
} A_FeedbackAlga;                   /* only the members these files reach */

typedef struct {
    u8 unk00[0x10];    /* 0x00 */
    AlgaChoice choice; /* 0x10 */
} AHChooseEncrypt;     /* only the members these files reach */

typedef struct {
    u8 unk00[0xC];     /* 0x00 */
    AlgaChoice choice; /* 0x0C */
} AHChooseFeedback;    /* only the members these files reach */

typedef struct MemPool MemPool;
typedef struct AsnOutStream AsnOutStream;

typedef struct {
    MemPool *pool;         /* 0x00 */
    u32 count;             /* 0x04 */
    u32 capacity;          /* 0x08 */
    void **elements;       /* 0x0C */
    u32 elemSize;          /* 0x10 */
    void *buffer;          /* 0x14 */
    char *encodeFieldName; /* 0x18 */
    AsnOutStream *stream;  /* 0x1C */
} AsnEncodeCtx;            /* 0x20 */

/* a multiprecision integer; this build's words are 64 bits wide */
typedef struct {
    s32 allocated; /* 0x00: words allocated */
    s32 length;    /* 0x04: words in use */
    u64 *value;    /* 0x08: least significant word first */
} CMPInt;          /* 0x0C */

/* the cipher object the DNAS one-shot functions create, run and destroy */
typedef struct DnasCipher DnasCipher;

/* the buffer func_006C5580 and func_006C55A0 pass on */
typedef struct DnasBlockBuffer DnasBlockBuffer;

/* platform layer: the C library behind a zero-length check */
extern void T_memset(void *s, s32 c, u32 n);
extern void T_memcpy(void *dst, const void *src, u32 n);
extern void T_memmove(void *dst, const void *src, u32 n);
extern void *T_malloc(u32 size);
extern void T_free(void *p);

/* running and destroying the cipher objects of the DNAS one-shots, where two of them use the same call */
extern s32 func_0072F338(DnasCipher *cipher, const u8 *input, u8 *output, s32 blocks);
extern s32 func_0072F3F0(DnasCipher *cipher);
extern s32 func_0073F670(DnasCipher *cipher, const u8 *input, u8 *output, s32 blocks);
extern s32 func_0073F728(DnasCipher *cipher);

extern s32 B_MemoryPoolRealloc(BsafeMemoryPool *pool, void **data, u32 size);
extern s32 B_MemoryPoolAlloc(BsafeMemoryPool *pool, void **data, u32 size);
extern s32 B_MemoryPoolAdoptHelper(BsafeMemoryPool *pool, void *data, u32 size, void (*destructor)(void *));
extern s32 B_InfoCacheFindInfo(const BsafeInfoCache *cache, void **value, const void *key);
extern s32 B_InfoCacheAddInfo(BsafeInfoCache *cache, const void *key, void *value);

extern s32 ConvertAlgaeError(s32 status);
extern s32 AlgorithmWrapCheck(BsafeAlgorithmObj *obj);
extern s32 RandomAlgorithmCheck(BsafeAlgorithmObj *randomAlg);
typedef s32 BsafeUpdate(BsafeAlgorithmObj *obj, u8 *output, u32 *outLen, u32 maxOutLen, const u8 *input, u32 inputLen,
                        BsafeAlgorithmObj *randomAlg, void *surrender);
extern BsafeUpdate B_AlgorithmEncryptUpdate, B_AlgorithmDecryptUpdate;

extern s32 BERDecodeUint2(const BER_ELEMENT *item, u16 *out);
extern s32 BERDecodeUnsignedInt(const BER_ELEMENT *item, ITEM *out);
extern s32 BERDecodeUnsignedIntPointer(const BER_ELEMENT *item, ITEM *out);
extern s32 DEREncodeUnsignedInt(AsnEncodeCtx *ctx, u32 tag, u8 *tagBytes, const ITEM *in);
extern s32 _A_DecodeType(u32 *recognized, u32 *decodedType, u32 *extraCount, ITEM *out, const u8 *data, u32 len);

extern s32 U_MemPoolCreate(MemPool **out);
extern s32 U_MemPoolMalloc(MemPool *pool, u32 size, void **out);

/* folds the seven 3-bit fields of a selection word into a schedule with a count in the top nibble */
static inline s32 wordTransformSchedule(s32 selection) {
    s32 count;
    s32 schedule = 0;
    s32 high;
    s32 i;

    high = (selection >> 28) & 15;
    if (high & 7) {
        count = high % 8;
    } else {
        count = 5;
    }
    for (i = 0; i < 7; ++i) {
        s32 shift = i * 4;

        schedule |= ((selection >> shift) & 7) << shift;
    }
    return (schedule & 0x0fffffff) | (count << 28);
}

/* a random seed from the disc drive's clock: day, hour, minute and second */
static inline u32 seedFromDiscClock(const Ps2DiscClock *clock) {
    union {
        u32 value;
        u8 bytes[4];
    } seed;

    seed.bytes[0] = clock->day;
    seed.bytes[1] = clock->hour;
    seed.bytes[2] = clock->minute;
    seed.bytes[3] = clock->second;
    return seed.value;
}

#endif

#endif
