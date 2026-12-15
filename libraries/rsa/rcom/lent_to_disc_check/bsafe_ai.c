// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > lent to disc check > bsafe_ai.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_ai.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_ai.c
/*
 * AIT_FeedbackCipher: the algorithm info type of a block cipher in a feedback mode, with the tables
 * that name the ciphers, the feedback modes and the paddings.
 */
#include "rcom/bsafe_aitype.h"
#include "rcom/ah.h"
#include "rcom/bsafe.h"

typedef struct BsafeInfoCacheFwd BsafeInfoCacheFwd;


/* The parameters name the cipher, the feedback mode and the padding, each with its own parameters.
 * The AddInfo looks the names up in the attribute tables below; the cipher and the feedback mode add
 * their parameters through the AddInfo of their AIT, and the 40-byte entry goes into the cache under
 * key. Padding type 2 (stream) needs feedback type 6 or 7 (cfb, cfb_pipelined), otherwise BE_ALGORITHM_INFO. */

typedef struct FeedbackCipherInfo {
    B_BLK_CIPHER_W_FEEDBACK_PARAMS params;  /* 0, copied names; the cached cipher and feedback infos
                                               in place of their parameters, paddingParams unused */
    B_AlgorithmInfoType *encryptionAIT;     /* 24 */
    B_AlgorithmInfoType *feedbackAIT;       /* 28 */
    int paddingType;              /* 32 */
    int feedbackType;             /* 36 */
} FeedbackCipherInfo;



extern AIAttrEntry bsafe_ai_AIE_aes;
extern AIAttrEntry bsafe_ai_AIE_des;
extern AIAttrEntry bsafe_ai_AIE_desx;
extern AIAttrEntry bsafe_ai_AIE_des_ede;
extern AIAttrEntry bsafe_ai_AIE_rc5;
extern AIAttrEntry bsafe_ai_AIE_rc5_64;
extern AIAttrEntry bsafe_ai_AIE_rc6;
extern AIAttrEntry bsafe_ai_AIE_rc2;
extern AIAttrEntry bsafe_ai_AIE_gencrypt;
extern AIAttrEntry bsafe_ai_AIE_cbc;
extern AIAttrEntry bsafe_ai_AIE_cbc_interleaved;
extern AIAttrEntry bsafe_ai_AIE_ecb;
extern AIAttrEntry bsafe_ai_AIE_ofb;
extern AIAttrEntry bsafe_ai_AIE_ofb_pipelined;
extern AIAttrEntry bsafe_ai_AIE_cfb;
extern AIAttrEntry bsafe_ai_AIE_cfb_pipelined;
extern AIAttrEntry bsafe_ai_AIE_nopad;
extern AIAttrEntry bsafe_ai_AIE_pad;
extern AIAttrEntry bsafe_ai_AIE_stream;

extern AIAttrEntry *bsafe_ai_FEEDBACK_ENCRYPTION_TABLE[];
extern AIAttrEntry *bsafe_ai_FEEDBACK_FEEDBACK_TABLE[];
extern AIAttrEntry *bsafe_ai_FEEDBACK_PADDING_TABLE[];

static int AITFeedbackCipherAddInfo();
static int AIFeedbackCipherNewHandler();

extern B_AlgorithmInfoTypeVTable bsafe_ai_V_TABLE;
extern B_AlgorithmInfoType AIT_FeedbackCipher;

int AI_FeedbackCipher(void **info)
{
    *info = &AIT_FeedbackCipher;
    return 0;
}

static int AITFeedbackCipherAddInfo(void *key, BsafeAlgorithmObj *algorithm,
                                    B_BLK_CIPHER_W_FEEDBACK_PARAMS *params)
{
    AIAttrEntry *encryption;
    AIAttrEntry *feedback;
    AIAttrEntry *padding;
    FeedbackCipherInfo *info;
    int status;

    if ((status = GetInternalAttributes(&encryption, bsafe_ai_FEEDBACK_ENCRYPTION_TABLE,
                                        params->encryptionMethodName)) != 0)
        return status;
    if ((status = GetInternalAttributes(&feedback, bsafe_ai_FEEDBACK_FEEDBACK_TABLE,
                                        params->feedbackMethodName)) != 0)
        return status;
    if ((status = GetInternalAttributes(&padding, bsafe_ai_FEEDBACK_PADDING_TABLE,
                                        params->paddingMethodName)) != 0)
        return status;
    if (padding->type == 2 && feedback->type != 6 && feedback->type != 7)
        return BE_ALGORITHM_INFO;

    if ((status = B_MemoryPoolAlloc(&algorithm->cache.pool, (void **)&info, 40)) != 0)
        return status;
    info->paddingType = padding->type;

    if ((status = B_MemoryPoolAllocAndCopy
         (&algorithm->cache.pool, (void **)&info->params.encryptionMethodName, params->encryptionMethodName,
          T_strlen(params->encryptionMethodName) + 1)) != 0)
        return status;
    info->encryptionAIT = encryption->ait;
    if ((status = (*encryption->ait->vTable->AddInfo)
         (encryption->ait, algorithm, params->encryptionParams)) != 0)
        return status;
    if ((status = B_InfoCacheFindInfo(&algorithm->cache, &info->params.encryptionParams,
                                      encryption->ait)) != 0)
        return status;

    if ((status = B_MemoryPoolAllocAndCopy
         (&algorithm->cache.pool, (void **)&info->params.feedbackMethodName, params->feedbackMethodName,
          T_strlen(params->feedbackMethodName) + 1)) != 0)
        return status;
    info->feedbackType = feedback->type;
    info->feedbackAIT = feedback->ait;
    if ((status = (*feedback->ait->vTable->AddInfo)
         (feedback->ait, algorithm, params->feedbackParams)) != 0)
        return status;
    if ((status = B_InfoCacheFindInfo(&algorithm->cache, &info->params.feedbackParams,
                                      feedback->ait)) != 0)
        return status;

    if ((status = B_MemoryPoolAllocAndCopy
         (&algorithm->cache.pool, (void **)&info->params.paddingMethodName, params->paddingMethodName,
          T_strlen(params->paddingMethodName) + 1)) != 0)
        return status;

    algorithm->flags |= 8;
    return B_InfoCacheAddInfo(&algorithm->cache, key, info);
}

/* Builds the AHFeedbackCipher from the entry the AddInfo above stored under key. */
static int AIFeedbackCipherNewHandler(void *key, BsafeAlgorithmObj *algorithm)
{
    FeedbackCipherInfo *info;
    void *encryptionInfo, *encryptionAIT, *feedbackAIT, *feedbackInfo;

    if (B_InfoCacheFindInfo(&algorithm->cache, &info, key) != 0)
        return 0;
    encryptionInfo = info->params.encryptionParams;
    encryptionAIT = info->encryptionAIT;
    feedbackAIT = info->feedbackAIT;
    feedbackInfo = info->params.feedbackParams;
    return (int)AHFeedbackCipherConstructor(0, &algorithm->extError, encryptionAIT, encryptionInfo,
                                            feedbackAIT, feedbackInfo,
                                            info->paddingType,
                                            info->feedbackType);
}
