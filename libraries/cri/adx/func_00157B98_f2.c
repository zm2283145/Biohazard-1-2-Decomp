// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > func_00157B98_f2.c */
/* CRI SKG: making the key of protected ADX data from a text. */
#define SKG_Init increment_adxb_key_module_reference_word_without_setup

extern const short skg_prim_tbl[1024];
extern int skg_init_count;

extern int SKG_Init(void);

/* Makes the three key values: each starts at a place of its own in the table of 1024 primes and, for every character
   of the text, moves to the place that the product with that character's prime gives. */
// src: PES6 src/middleware/cri/adx_bau/func_00157B98.c func_00157B98
int SKG_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1, unsigned short *k2) {
    int i;
    short a;
    short b;
    short c;
    if (skg_init_count == 0) {
        SKG_Init();
    }
    *k0 = 0;
    *k1 = 0;
    *k2 = 0;
    /* @bug: refuses only a missing text whose length is also 0 or less; with either fault alone it goes on. */
    if ((str == 0) && (len <= 0)) {
        return 0;
    }
    a = skg_prim_tbl[256];
    for (i = 0; i < len; i++) {
        a = skg_prim_tbl[(a * skg_prim_tbl[128 + str[i]]) % 1024];
    }

    b = skg_prim_tbl[512];
    for (i = 0; i < len; i++) {
        b = skg_prim_tbl[(b * skg_prim_tbl[128 + str[i]]) % 1024];
    }

    c = skg_prim_tbl[768];
    for (i = 0; i < len; i++) {
        c = skg_prim_tbl[(c * skg_prim_tbl[128 + str[i]]) % 1024];
    }

    *k0 = a;
    *k1 = b;
    *k2 = c;
    return 0;
}
