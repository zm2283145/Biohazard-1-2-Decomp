// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > bn_bnme.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_bnme.c). The cache of the modular exponentiation
   methods (BN_bnme_*): up to 32 entries {getMeth, minBits, maxBits, flags} sorted by minBits, and BN_library_init,
   which fills it from a table. */

/* the donor headers' and sources' names for these */
#define g_bnme_array D_00720230
#define g_bnme_count D_007153A8
#include "rcom/bn_me.h"
#include <string.h>
#define BNME_MAX 32

extern BNME_ENTRY g_bnme_array[BNME_MAX];

extern int g_bnme_count;

/* Returns entry idx of the cache, 0 past the end. */
// src: OPENBN ref/rcom-1.1.0/bn_bnme.c BN_bnme_get_info
void *BN_bnme_get_info(int idx) {
    if (idx >= g_bnme_count) {
        return 0;
    } else {
        return &g_bnme_array[idx];
    }
}

// src: OPENBN ref/rcom-1.1.0/bn_bnme.c BN_bnme_delete
int BN_bnme_delete(int idx) {
    int i;

    if (idx < g_bnme_count) {
        i = idx;
        while (i + 1 < g_bnme_count) {
            memcpy(&g_bnme_array[i], &g_bnme_array[i + 1], 16);
            i++;
        }
        g_bnme_count = g_bnme_count - 1;
        return 0;
    }
    return 1;
}

// src: OPENBN ref/rcom-1.1.0/bn_bnme.c BN_bnme_clear
void BN_bnme_clear(void) {
    g_bnme_count = 0;
}

/* Registers a modular exponentiation method for a range of modulus sizes, given in 64-bit words, or in bits when
   flags bit 1 is set (-1 takes the method's own size). A soft method (flags bit 0) yields to the hard ones; entries
   the new one covers are trimmed or dropped. Returns 0, or the method's or the insert's error. */
// src: OPENBN ref/rcom-1.1.0/bn_bnme.c BN_bnme_set (the word size here is 64 bits, not 32; the soft loop is a while)
int BN_bnme_set(void *getMeth, int minBits, int maxBits, int flags) {
    int i;
    int soft;
    int ret;
    int eflags;
    int best;
    BN_ME_METH *meth;

    best = -1;
    meth = (*(BN_ME_METH *(*)(void))getMeth)();
    ret = (*meth->initFn)(meth);
    if (ret != 0)
        return ret;
    if (!(flags & 2)) {
        if (minBits != -1)
            minBits = minBits * 64 - 63;
        if (maxBits != -1)
            maxBits = maxBits * 64;
    }
    if (minBits == -1 || maxBits == -1) {
        if (minBits == -1)
            minBits = (meth->nwords != 0) ? ((meth->nwords - 1) * 64 + 1) : 0;
        if (maxBits == -1)
            maxBits = (meth->nwords != 0) ? (meth->nwords * 64) : 0x7fffffff;
    }
    flags |= 2;
    soft = flags & 1;
    best = -1;
    for (i = 0; i < g_bnme_count; i++) {
        eflags = g_bnme_array[i].flags & 1;
        if (eflags == 0 && best == -1)
            best = i;
        if ((soft && eflags) == soft) {
            if (g_bnme_array[i].minBits >= minBits)
                break;
        }
    }
    if (i == g_bnme_count) {
        if (soft)
            i = (best != -1) ? best : 0;
        ret = BN_bnme_insert(getMeth, minBits, maxBits, flags, i);
        return ret;
    } else {
        ret = BN_bnme_insert(getMeth, minBits, maxBits, flags, i);
        if (ret != 0)
            return ret;
        best = best + 1;
        i = i + 1;
        if (i == g_bnme_count)
            return 0;
        if (soft) {
            while ((eflags = g_bnme_array[i].flags & 1) == soft) {
                if (g_bnme_array[i].maxBits <= maxBits) {
                    BN_bnme_delete(i);
                    best = best - 1;
                } else if (g_bnme_array[i].minBits <= maxBits) {
                    g_bnme_array[i].minBits = maxBits + 1;
                    break;
                }
                if (i >= best)
                    break;
            }
        } else {
            for (;;) {
                if (g_bnme_array[i].maxBits <= maxBits) {
                    BN_bnme_delete(i);
                } else {
                    if (g_bnme_array[i].minBits <= maxBits) {
                        g_bnme_array[i].minBits = maxBits + 1;
                        break;
                    } else
                        break;
                }
                if (i >= g_bnme_count)
                    break;
            }
        }
    }
    return 0;
}

// src: OPENBN ref/rcom-1.1.0/bn_bnme.c BN_library_init
int BN_library_init(BNME_ENTRY *table) {
    int i;

    i = 0;
    while (table[i].getMeth != 0) {
        BN_bnme_set(table[i].getMeth, table[i].minBits, table[i].maxBits, table[i].flags);
        i = i + 1;
    }
    return 0;
}

#ifdef VERSION_F2
unsigned int __tbl_D_007153A8_f2_0[2] __asm__("D_007153A8") __attribute__((section(".data.D_007153A8"))) = {
    0x00000000U, 0x00000000U,
};
#else
unsigned int __tbl_D_007153A8_f1_0[2] __asm__("D_007153A8") __attribute__((section(".data.D_007153A8"))) = {
    0x00000000U, 0x00000000U,
};
#endif
