// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BA8478.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   bn_mont_ctx_new_word: allocates a Montgomery method record together with its BN_MONT_CTX in one block; returns 1
   when out of memory. */

/* the shared headers below still use these donor placeholders */
#define func_00BA5648 BN_MONT_CTX_init
#include "http/montgomery_state.h"
#include "nethttp/sslc/mem.h"

typedef struct {
    int method;
    unsigned char reserved04[12];
    BN_MONT_CTX *mont;
    int field14, field18;
    unsigned char reserved1c[4];
} MontgomeryWork;

typedef struct {
    MontgomeryWork work;
    BN_MONT_CTX storage;
} MontgomeryAllocation;

extern void *memset(void *dst, int value, size_t size);

// src: PES6 src/overlays/https/func_00BA8478.c func_00BA8478
int bn_mont_ctx_new_word(int method, MontgomeryWork **out) {
    MontgomeryAllocation *allocation = R_malloc(sizeof(*allocation));
    if (!allocation) {
        return 1;
    }
    memset(&allocation->work, 0, sizeof(allocation->work));
    allocation->work.method = method;
    allocation->work.mont = &allocation->storage;
    BN_MONT_CTX_init(&allocation->storage);
    allocation->work.field14 = 0;
    allocation->work.field18 = 0;
    *out = &allocation->work;
    return 0;
}
