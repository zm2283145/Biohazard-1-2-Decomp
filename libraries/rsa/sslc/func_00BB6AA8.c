// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB6AA8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   md2_block: MD2's transform of one 16-byte block, updating the state and checksum.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6AA8.c. */

#include "http/ssleay_091b_types.h"

extern void *memcpy(void *, const void *, size_t);

extern void *memset(void *, int, size_t);

unsigned int S[256] = {
     41,  46,  67, 201, 162, 216, 124,   1,
     61,  54,  84, 161, 236, 240,   6,  19,
     98, 167,   5, 243, 192, 199, 115, 140,
    152, 147,  43, 217, 188,  76, 130, 202,
     30, 155,  87,  60, 253, 212, 224,  22,
    103,  66, 111,  24, 138,  23, 229,  18,
    190,  78, 196, 214, 218, 158, 222,  73,
    160, 251, 245, 142, 187,  47, 238, 122,
    169, 104, 121, 145,  21, 178,   7,  63,
    148, 194,  16, 137,  11,  34,  95,  33,
    128, 127,  93, 154,  90, 144,  50,  39,
     53,  62, 204, 231, 191, 247, 151,   3,
    255,  25,  48, 179,  72, 165, 181, 209,
    215,  94, 146,  42, 172,  86, 170, 198,
     79, 184,  56, 210, 150, 164, 125, 182,
    118, 252, 107, 226, 156, 116,   4, 241,
     69, 157, 112,  89, 100, 113, 135,  32,
    134,  91, 207, 101, 230,  45, 168,   2,
     27,  96,  37, 173, 174, 176, 185, 246,
     28,  70,  97, 105,  52,  64, 126,  15,
     85,  71, 163,  35, 221,  81, 175,  58,
    195,  92, 249, 206, 186, 197, 234,  38,
     44,  83,  13, 110, 133,  40, 132,   9,
    211, 223, 205, 244,  65, 129,  77,  82,
    106, 220,  55, 200, 108, 193, 171, 250,
     36, 225, 123,   8,  12, 189, 177,  74,
    120, 136, 149, 139, 227,  99, 232, 109,
    233, 203, 213, 254,  59,   0,  29,  57,
    242, 239, 183,  14, 102,  88, 208, 228,
    166, 119, 114, 248, 235, 117,  75,  10,
     49,  68,  80, 180, 143, 237,  31,  26,
    219, 153, 141,  51, 159,  17, 131,  20,
};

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
