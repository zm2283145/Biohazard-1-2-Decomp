// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAF0E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   des_encrypt: one DES block in place with a key schedule, either direction, with the initial and final
   permutations; the S-boxes come from RCOM's common data.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAF0E0.c. */

#include "http/types_5.h"

typedef unsigned long DES_LONG;

typedef struct {
    u8 pad[0x240];
    DES_LONG sbox[8][64];
} Tables;

extern const Tables *get_common_global(void);

#define ROTATE(a, n) (((a) >> (n)) + ((a) << (32 - (n))))

#define D_ENCRYPT(LL, R, S)                                                                        \
    {                                                                                              \
        DES_LONG shifted;                                                                          \
        const Tables *tables = get_common_global();                                                    \
        t = (R) ^ s[(S) + 1];                                                                      \
        u = (R) ^ s[(S)];                                                                          \
        shifted = (t >> 4) + (t << (32 - 4));                                                      \
        t = shifted;                                                                               \
        LL ^= tables->sbox[0][(u >> 2L) & 0x3f] ^ tables->sbox[2][(u >> 10L) & 0x3f] ^             \
              tables->sbox[4][(u >> 18L) & 0x3f] ^ tables->sbox[6][(u >> 26L) & 0x3f] ^            \
              tables->sbox[1][(t >> 2L) & 0x3f] ^ tables->sbox[3][(t >> 10L) & 0x3f] ^             \
              tables->sbox[5][(t >> 18L) & 0x3f] ^ tables->sbox[7][(t >> 26L) & 0x3f];             \
    }

#define PERM_OP(a, b, t, n, m) ((t) = ((((a) >> (n)) ^ (b)) & (m)), (b) ^= (t), (a) ^= ((t) << (n)))

#define IP(l, r)                                                                                   \
    {                                                                                              \
        register DES_LONG tt;                                                                      \
        PERM_OP(r, l, tt, 4, 0x0f0f0f0fL);                                                         \
        PERM_OP(l, r, tt, 16, 0x0000ffffL);                                                        \
        PERM_OP(r, l, tt, 2, 0x33333333L);                                                         \
        PERM_OP(l, r, tt, 8, 0x00ff00ffL);                                                         \
        PERM_OP(r, l, tt, 1, 0x55555555L);                                                         \
    }

#define FP(l, r)                                                                                   \
    {                                                                                              \
        register DES_LONG tt;                                                                      \
        PERM_OP(l, r, tt, 1, 0x55555555L);                                                         \
        PERM_OP(r, l, tt, 8, 0x00ff00ffL);                                                         \
        PERM_OP(l, r, tt, 2, 0x33333333L);                                                         \
        PERM_OP(r, l, tt, 16, 0x0000ffffL);                                                        \
        PERM_OP(l, r, tt, 4, 0x0f0f0f0fL);                                                         \
    }

// src: PES6 src/overlays/https/func_00BAF0E0.c func_00BAF0E0
void des_encrypt(DES_LONG *data, const DES_LONG *ks, int enc) {
    register DES_LONG l, r, u, t;

    register int i;

    const DES_LONG *s;

    r = data[0];
    l = data[1];

    IP(r, l);

    r = ROTATE(r, 29) & 0xffffffffL;
    l = ROTATE(l, 29) & 0xffffffffL;

    s = ks;

    if (enc) {
        for (i = 0; i < 32; i += 8) {
            D_ENCRYPT(l, r, i + 0);
            D_ENCRYPT(r, l, i + 2);
            D_ENCRYPT(l, r, i + 4);
            D_ENCRYPT(r, l, i + 6);
        }

    } else {
        for (i = 30; i > 0; i -= 8) {
            D_ENCRYPT(l, r, i - 0);
            D_ENCRYPT(r, l, i - 2);
            D_ENCRYPT(l, r, i - 4);
            D_ENCRYPT(r, l, i - 6);
        }
    }

    l = ROTATE(l, 3) & 0xffffffffL;
    r = ROTATE(r, 3) & 0xffffffffL;

    FP(r, l);
    data[0] = l;
    data[1] = r;
    l = r = t = u = 0;
}
