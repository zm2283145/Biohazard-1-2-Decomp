// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > rcom_extra_nsa.c */
/* netdnas: big number helpers of the RSA RCOM library's modular exponentiation: the exponent's window table, the trial
   quotient of a division and the shift right (the bodies are the library's own). */

#define CMP_BitLengthOfCMPInt func_0071CD90
#define CMP_ComputeWindowTable func_0071E0D0
#define CMP_Constructor func_0071E398
#define CMP_Destructor func_0071E3A8
#define CMP_DivideTwoWordsByWord func_0071FAB0
#define CMP_EstimateMSWQuotient func_0071F8F0
#define CMP_GetBitsAtIndex func_0071E268
#define CMP_GetWindowSize func_0071E228
#define CMP_Move func_0071C740
#define CMP_Multiply func_0071F0B0
#define CMP_ShiftRightByBits func_00721188
#define CMP_reallocNoCopy func_0071E4F0

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define T_malloc func_00714330
#define CMP_ShiftRightByCMPWords func_00710638
#define func_0071C740 func_0070BC48
#define func_0071CD90 func_0070C298
#define func_0071E228 func_0070D730
#define func_0071E268 func_0070D770
#define func_0071E398 func_0070D8A0
#define func_0071E3A8 func_0070D8B0
#define func_0071F0B0 func_0070E5B8
#define func_0071FAB0 f2_func_0070EFB8
#endif

#include "rcom/bsafe.h"
#include "rcom/checksurrender.h"
#include "rcom/cmp.h"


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

#ifdef VERSION_F1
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
#endif /* VERSION_F1 */
