// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXKEY_GenerateKey.c */
/* CRI ADX keys (SKG): making a key from a text.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
#define ADXKEY_GenerateKey SKG_GenerateKey
#define ADXKEY_Init increment_adxb_key_module_reference_word_without_setup
#define adxkey_init_cnt skg_init_count
#ifdef VERSION_F2   /* File 2's names for these */
#define skg_tbl skg_prim_tbl
#endif
#include "cri/skg.h"

extern int adxkey_init_cnt;

int ADXKEY_Init(void);

/* Makes the three 16-bit key values from a text: each starts at its own table entry and is stepped through the table by
   every character. */
// src: DW4 src/cri/adxenc.c ADXKEY_GenerateKey
int ADXKEY_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1, unsigned short *k2) {
    int i;
    short a;
    short b;
    short c;

    if (adxkey_init_cnt == 0) {
        ADXKEY_Init();
    }
    *k0 = 0;
    *k1 = 0;
    *k2 = 0;
    if (str == 0 && len <= 0) {
        return 0;
    }
    a = skg_tbl[256];
    for (i = 0; i < len; i++) {
        a = skg_tbl[a * skg_tbl[128 + str[i]] % 1024];
    }
    b = skg_tbl[512];
    for (i = 0; i < len; i++) {
        b = skg_tbl[b * skg_tbl[128 + str[i]] % 1024];
    }
    c = skg_tbl[768];
    for (i = 0; i < len; i++) {
        c = skg_tbl[c * skg_tbl[128 + str[i]] % 1024];
    }
    *k0 = a;
    *k1 = b;
    *k2 = c;
    return 0;
}
