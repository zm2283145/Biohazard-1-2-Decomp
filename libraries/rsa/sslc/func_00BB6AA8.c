// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB6AA8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   md2_block: MD2's transform of one 16-byte block, updating the state and checksum.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6AA8.c. */

#include "http/ssleay_091b_types.h"

extern void *memcpy(void *, const void *, size_t);

extern void *memset(void *, int, size_t);

extern unsigned int S[256];

// src: PES6 src/overlays/https/func_00BB6AA8.c func_00BB6AA8
void md2_block(MD2_CTX *c, unsigned char *d) {
    register unsigned int t;
    register unsigned int *sp1;
    register unsigned int *sp2;
    register int i;
    register int j;
    unsigned int state[48];
    sp1 = c->state;
    sp2 = c->cksm;
    j = sp2[16 - 1];
    for (i = 0; i < 16; i++) {
        state[i] = sp1[i];
        state[i + 16] = (t = d[i]);
        state[i + 32] = t ^ sp1[i];
        j = (sp2[i] ^= S[t ^ j]);
    }

    t = 0;
    for (i = 0; i < 18; i++) {
        for (j = 0; j < 48; j += 8) {
            t = (state[j + 0] ^= S[t]);
            t = (state[j + 1] ^= S[t]);
            t = (state[j + 2] ^= S[t]);
            t = (state[j + 3] ^= S[t]);
            t = (state[j + 4] ^= S[t]);
            t = (state[j + 5] ^= S[t]);
            t = (state[j + 6] ^= S[t]);
            t = (state[j + 7] ^= S[t]);
        }

        t = (t + i) & 0xff;
    }

    memcpy(sp1, state, 16 * (sizeof(unsigned int)));
    memset(state, 0, 48 * (sizeof(unsigned int)));
}
