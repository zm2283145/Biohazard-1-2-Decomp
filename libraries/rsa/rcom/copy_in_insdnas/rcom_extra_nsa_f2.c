// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_nsa_f2.c */
/* insdnas: functions of the RSA RCOM library that the library list does not link. The bodies are the library's own;
   the #defines below stand for this overlay's names. */

#define AHChooseEncryptDecryptFinal AHChooseEncryptEncryptFinal
#define AHChooseEncryptDecryptUpdate func_006B39F0
#define AH_RSAEncryptionDecryptFinal func_006B47F0
#define AH_RSASignatureDecryptFinal func_006B48F0
#define CMP_ComputeWindowTable func_006BEAA8
#define CMP_DivideTwoWordsByWord func_006C0488
#define CMP_EstimateMSWQuotient func_006C02C8
#define CMP_GetBitsAtIndex func_006BEC40
#define CMP_ShiftRightByBits func_006C1B60
#define CMP_ShiftRightByCMPWords func_006C1B08
#define T_free func_006C8E58

#include "rcom/ah.h"
#include "rcom/bsafe.h"
#include "rcom/checksurrender.h"
#include "rcom/cmp.h"

// src: OPENBN ref/rcom-1.1.0 AH_RSAEncryptionDecryptFinal
int AH_RSAEncryptionDecryptFinal(AH_RSAEncryption *this_, void *output, unsigned int *outLen, unsigned int maxOutLen,
                                    void *randomAlg, void *surrender)
{
    unsigned int decryptedLen;
    ITEM unpadded;
    int status;
    (void)randomAlg;

    status = AHChooseEncryptDecryptUpdate(&this_->base, this_->accumBuffer, &decryptedLen, this_->accumAllocSize,
                                            this_->accumBuffer, this_->accumUsed, 0, surrender);
    if (status != 0)
        return status;
    {
        unsigned int scratch2;
        status = AHChooseEncryptDecryptFinal(&this_->base, 0, &scratch2, 0, 0, surrender);
    }
    if (status != 0)
        return status;
    this_->accumUsed = 0;
    {
        AHRsaCryptFn decryptFn;
        decryptFn = this_->rsaMethods->unpad;
        status = decryptFn(this_, &unpadded, decryptedLen);
    }
    if (status != 0)
        return status;
    if (this_->accumAllocSize - 11 < unpadded.len)
        return BE_INPUT_DATA;
    *outLen = unpadded.len;
    if (maxOutLen < unpadded.len)
        return BE_OUTPUT_LEN;
    T_memcpy(output, unpadded.data, unpadded.len);
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 AH_RSASignatureDecryptFinal
int AH_RSASignatureDecryptFinal(AH_RSAEncryption *this_, void *output, unsigned int *outLen, unsigned int maxOutLen,
                                   void *randomAlg, void *surrender)
{
    unsigned int decryptedLen;
    ITEM unpadded;
    int status;
    (void)randomAlg;

    decryptedLen = *outLen;
    status = AHChooseEncryptDecryptUpdate(&this_->base, output, &decryptedLen, this_->accumAllocSize,
                                            this_->accumBuffer, this_->accumUsed, 0, surrender);
    if (status != 0)
        return status;
    T_memcpy(this_->accumBuffer, output, decryptedLen);
    {
        unsigned int scratch2;
        status = AHChooseEncryptDecryptFinal(&this_->base, 0, &scratch2, 0, 0, surrender);
    }
    if (status != 0)
        return status;
    this_->accumUsed = 0;
    {
        AHRsaCryptFn decryptFn;
        decryptFn = this_->rsaMethods->unpad;
        status = decryptFn(this_, &unpadded, decryptedLen);
    }
    if (status != 0)
        return status;
    if (this_->accumAllocSize - 11 < unpadded.len)
        return BE_INPUT_DATA;
    *outLen = unpadded.len;
    if (maxOutLen < unpadded.len)
        return BE_OUTPUT_LEN;
    T_memcpy(output, unpadded.data, unpadded.len);
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 CMP_ComputeWindowTable
/* Scans the exponent from the top with CMP_GetBitsAtIndex and stores (bits used, window value) for
 * each window in a new array; *maxWindow gets the largest window value. 0x104 when *table is not 0,
 * 0x100 when the allocation fails. */
int CMP_ComputeWindowTable(CMPInt *e, int *wbits, unsigned int **table,
                           int *tableLen, int *maxWindow)
{
    int bits;
    int wsize;
    int n;
    int i;
    int idx;
    int best;
    int rc;
    int used;
    int val;
    int u;

    best = 0;
    do {
        if (*table != 0) {
            rc = 0x104;
            break;
        }
        bits = CMP_BitLengthOfCMPInt(e);
        wsize = CMP_GetWindowSize(bits);
        *wbits = wsize;
        n = ((bits + wsize - 2) / wsize) * 2 + 2;
        *tableLen = n;
        *table = (unsigned int *)T_malloc(n * 4);
        if (*table == 0) {
            *tableLen = 0;
            rc = 0x100;
            break;
        }
        T_memset(*table, 0, *tableLen * 4);
        i = 0;
        idx = bits - 2;
        do {
            if ((rc = CMP_GetBitsAtIndex(e, idx, *wbits, &used, &val)) != 0)
                break;
            u = used;
            (*table)[i] = u;
            (*table)[i + 1] = val;
            i += 2;
            idx -= u;
            if (best < val)
                best = val;
        } while (idx >= 0);
    } while (0);
    *maxWindow = best;
    return rc;
}

// src: OPENBN ref/rcom-1.1.0 CMP_EstimateMSWQuotient
/* One trial quotient word for CMP_ModularReduce: divides the two leading words of the remainder by
 * the leading word of the modulus (on scratch copies of their top words) and returns q and
 * prod = q * modulus; both are 0 when the remainder is not longer than the modulus. The returns of
 * CMP_ShiftRightByCMPWords and of the last CMP_Multiply are not checked. */
int CMP_EstimateMSWQuotient(CMPInt *rem, CMPInt *modulus, CMPInt *q, CMPInt *prod)
{
    CMPInt topRem;
    CMPInt topMod;
    unsigned long quotWord;
    unsigned long remWord;
    int mlen;
    int rlen;
    int n;
    int m;
    unsigned long dv;
    unsigned long hi;
    unsigned long lo;
    int rc;

    CMP_Constructor(&topRem);
    CMP_Constructor(&topMod);

    do {
        mlen = modulus->length;
        rlen = rem->length;
        if (mlen >= rlen) {
            if (prod->allocated <= 0) {
                if ((rc = CMP_reallocNoCopy(2, prod)) != 0)
                    break;
            }
            prod->value[0] = 0;
            prod->length = 1;
            if (q->allocated <= 0) {
                if ((rc = CMP_reallocNoCopy(2, q)) != 0)
                    break;
            }
            q->value[0] = 0;
            q->length = 1;
            rc = 0;
            break;
        }
        if ((rc = CMP_Move(rem, &topRem)) != 0)
            break;
        if ((rc = CMP_Move(modulus, &topMod)) != 0)
            break;
        n = rlen - 3;
        if (n < 0)
            n = 0;
        CMP_ShiftRightByCMPWords(n, &topRem);
        m = mlen - 2;
        if (m < 0)
            m = 0;
        CMP_ShiftRightByCMPWords(m, &topMod);
        dv = topMod.value[topMod.length - 1];
        hi = topRem.value[topRem.length - 1];
        lo = topRem.value[topRem.length - 2];
        CMP_DivideTwoWordsByWord(dv, hi, lo, &quotWord, &remWord);
        q->value[0] = quotWord;
        q->length = 1;
        CMP_Multiply(q, modulus, prod);
    } while (0);

    CMP_Destructor(&topRem);
    CMP_Destructor(&topMod);
    return rc;
}

// src: OPENBN ref/rcom-1.1.0 CMP_ShiftRightByBits
/* Shifts right by n bits in place: whole words through CMP_ShiftRightByCMPWords, then the remaining
 * 0-63 bits. */
int CMP_ShiftRightByBits(int bits, CMPInt *x)
{
    int remBits;
    int invShift;
    int top;
    unsigned long *p;

    if (bits <= 0)
        return 0;

    if (bits >= 64) {
        int wordShift = bits / 64;
        int rc = CMP_ShiftRightByCMPWords(wordShift, x);
        if (rc != 0)
            return rc;
        bits -= wordShift * 64;
        if (bits == 0)
            return 0;
    }

    remBits = bits;
    invShift = 64 - remBits;
    top = x->length - 1;
    p = x->value;

    if (top > 0) {
        unsigned long *q = p;
        int n = top;
        do {
            n--;
            q[0] = (q[0] >> remBits) | (q[1] << invShift);
            q++;
        } while (n != 0);
    }

    p[top] >>= remBits;
    if (p[top] == 0) {
        if (top != 0)
            x->length--;
    }
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolAdoptHelper (the same code; this copy takes the size before the block)
/* Records the block `data` of `size` bytes, with its destructor, in the pool; grows the table of entries by ten when it is
   full. 600 when the table cannot grow. */
int func_006C4A20(BsafeMemoryPool *pool, unsigned int size, void *data, BsafeDestructorFn destructor)
{
    if (pool->capacity < pool->count + 1) {
        unsigned int newCapacity = pool->count + 10;
        void *newBuf = T_malloc(newCapacity * sizeof(BsafePoolEntry));
        if (newBuf == 0)
            return 600;
        T_memcpy(newBuf, pool->entries, pool->count * sizeof(BsafePoolEntry));
        T_free(pool->entries);
        pool->entries = newBuf;
        pool->capacity = newCapacity;
    }
    pool->entries[pool->count].dataPtr = data;
    pool->entries[pool->count].size = size;
    {
        unsigned int cnt = pool->count;
        pool->entries[cnt].destructor = destructor;
        cnt++;
        pool->count = cnt;
    }
    return 0;
}
