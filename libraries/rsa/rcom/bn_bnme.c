// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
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
