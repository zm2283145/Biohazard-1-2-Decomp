// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxenc_1.c */
/* CRI ADX keys of the encoder (ADXKEY): starting and ending, errors, and making keys.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
#define ADXKEY_CallErrFunc invoke_optional_ADX_encoder_module_callback_with_value
#define ADXKEY_EntryErrFunc set_optional_ADX_encoder_module_callback_and_context
#define ADXKEY_GetDefKey derive_default_ADX_encoder_key_triple_from_six_cri_mw_bytes
#define CRI_MW D_0021CA18
#define adxkey_err_func D_001FACCC
#define adxkey_err_obj D_001FACD0
#ifdef VERSION_F2   /* File 2's names for these */
#define skg_tbl skg_prim_tbl
#endif
#include "cri/skg.h"

extern void (*adxkey_err_func)(void *obj, const char *msg);
extern void *adxkey_err_obj;
extern const char CRI_MW[];    /* "CRI-MW" */

int adxkey_init_cnt = 0;

const char D_0021CA18[] = "CRI-MW";

#ifndef VERSION_F2
char D_0021CA20[56] = "\nADXENC/PS2EE Ver.1.08 Build:Jul 28 2003 17:49:56\n";
#endif

#ifndef VERSION_F2
void (*D_001FACCC)(void *obj, const char *msg) = 0;
#endif

/* Registers the function errors go to. */
// src: DW4 src/cri/adxenc.c ADXKEY_EntryErrFunc
int ADXKEY_EntryErrFunc(void (*func)(void *obj, const char *msg), void *obj) {
    adxkey_err_func = func;
    adxkey_err_obj = obj;
    return 0;
}

/* Passes msg to the registered error function, when there is one. */
// src: DW4 src/cri/adxenc.c ADXKEY_CallErrFunc
int ADXKEY_CallErrFunc(const char *msg) {
    if (adxkey_err_func != 0) {
        adxkey_err_func(adxkey_err_obj, msg);
    }
    return 0;
}

/* Counts one more user of the library; returns 0. */
// src: DW4 src/cri/adxenc.c ADXKEY_Init
int ADXKEY_Init(void) {
    adxkey_init_cnt += 1;
    return 0;
}

/* Counts one user of the library less; returns 0. */
// src: DW4 src/cri/adxenc.c ADXKEY_Finish
int ADXKEY_Finish(void) {
    adxkey_init_cnt -= 1;
    return 0;
}

/* Makes the three 16-bit key values from a text: each starts at its own table entry and is stepped through the table
   by every character. */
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
    /* @bug: refuses only a missing text whose length is also 0 or less; with either fault alone it goes on. */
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

/* The key of sounds without a key text of their own, made from "CRI-MW". */
// src: DW4 src/cri/adxenc.c ADXKEY_GetDefKey
int ADXKEY_GetDefKey(unsigned short *k0, unsigned short *k1, unsigned short *k2) {
    if (adxkey_init_cnt == 0) {
        ADXKEY_Init();
    }
    ADXKEY_GenerateKey(CRI_MW, 6, k0, k1, k2);
    return 0;
}

/* Steps the key value: multiplies it by *mul and adds *add. */
// src: DW4 src/cri/adxenc.c ADXKEY_GetNextKey
int ADXKEY_GetNextKey(unsigned short *x, unsigned short *mul, unsigned short *add) {
    *x = *x * *mul + *add;
    return 0;
}

#ifndef VERSION_F2
unsigned int __tbl_D_001FACD0_f1_0[2] __asm__("D_001FACD0") __attribute__((section(".data.D_001FACD0"))) = {
    0x00000000U, (unsigned int)D_0021CA20,
};
#endif
