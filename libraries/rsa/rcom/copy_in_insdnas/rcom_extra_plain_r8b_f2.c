// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_plain_r8b_f2.c */
/* insdnas: functions of the RSA RCOM library that the library list does not link. The bodies are the library's own;
   the #defines below stand for this overlay's names. */

#define AHFeedbackCipherEncryptInit func_006B2CF8
#define AH_RSAEncryptionInitCommon func_006B49F8
#define B_MemoryPoolFindAllocedObject func_006C4D00
#define T_free func_006C8E58
#define free func_006B1498
#define malloc func_006B1160
#define realloc func_006B1638

#include "rcom/ah.h"
#include "rcom/bsafe.h"

int AH_RSAEncryptionInitCommon(AH_RSAEncryption *this_, int isEncrypt);

// src: OPENBN ref/rcom-1.1.0 AHFeedbackCipherEncryptInit
int AHFeedbackCipherEncryptInit(AHFeedbackCipher *this_, void *key, void *chooser, void *surrender)
{
    unsigned int blockLenA, blockLenB;
    void *newBuf;
    int status;

    status = AHChooseBlockCryptorEncryptInit(&this_->blockCryptor, key, chooser, surrender);
    if (status != 0)
        return status;
    status = AHChooseBlockCryptorGetBlockLen(&this_->blockCryptor, &blockLenA);
    if (status != 0)
        return status;
    status = AHChooseFeedbackEncryptInit(&this_->feedback, chooser, surrender);
    if (status != 0)
        return status;
    status = AHChooseFeedbackGetBlockLen(&this_->feedback, &blockLenB);
    if (status != 0)
        return status;
    if (blockLenB != blockLenA)
        return BE_INPUT_DATA;

    if (this_->buffer != 0) {
        T_memset(this_->buffer, 0, this_->blockLen * 2);
        T_free(this_->buffer);
    }
    this_->blockLen = blockLenB;
    newBuf = T_malloc(blockLenB * 2);
    this_->buffer = newBuf;
    this_->bufferedLen = 0;
    return newBuf != 0 ? status : BE_ALLOC;
}

// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolFree (the same code, but this copy returns a status)
/* Zeroes and frees the block *pData of the pool, or calls its destructor, and clears *pData; 600 when the pool does
 * not hold it. */
int func_006C4C10(BsafeMemoryPool *pool, void **pData)
{
    BsafePoolEntry *entry = B_MemoryPoolFindAllocedObject(pool, *pData);
    if (entry == 0)
        return 600;
    if (entry->destructor != 0) {
        entry->destructor(entry->dataPtr);
    } else {
        T_memset(*pData, 0, entry->size);
        T_free(*pData);
    }
    entry->dataPtr = 0;
    *pData = 0;
    return 0;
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

// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolFindAllocedObject
BsafePoolEntry *B_MemoryPoolFindAllocedObject(BsafeMemoryPool *pool, void *dataPtr)
{
    unsigned int i;
    BsafePoolEntry *entry;

    if (dataPtr == 0)
        return 0;
    i = pool->count;
    entry = pool->entries;
    while (i-- > 0) {
        if (entry->dataPtr == dataPtr)
            return entry;
        entry++;
    }
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 T_malloc
void *T_malloc(unsigned int size)
{
    if (size == 0)
        size = 1;
    return malloc(size);
}

// src: OPENBN ref/rcom-1.1.0 T_realloc
void *T_realloc(void *ptr, unsigned int size)
{
    void *result;
    if (ptr == 0)
        return T_malloc(size);
    result = realloc(ptr, size != 0 ? size : 1);
    if (result == 0)
        free(ptr);
    return result;
}
