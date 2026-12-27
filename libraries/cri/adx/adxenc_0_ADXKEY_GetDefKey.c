// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXKEY_GetDefKey.c */
/* CRI ADX keys (SKG): the default key.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
#define ADXKEY_GenerateKey SKG_GenerateKey
#define ADXKEY_GetDefKey derive_default_adxb_key_triple_from_six_owned_cri_mw_bytes
#define ADXKEY_Init increment_adxb_key_module_reference_word_without_setup
#define CRI_MW D_0021B7E0
#define adxkey_init_cnt skg_init_count

extern int adxkey_init_cnt;
extern const char CRI_MW[];    /* "CRI-MW" */

int ADXKEY_Init(void);
int ADXKEY_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1, unsigned short *k2);

const char D_0021B7E0[80] =
    "CRI-MW\0\0"
    "E1060101 ADXB_DecodeHeaderAdx: \0"
    "can't play AHX data by this handle";

/* The key of sounds without a key text of their own, made from "CRI-MW". */
// src: DW4 src/cri/adxenc.c ADXKEY_GetDefKey
int ADXKEY_GetDefKey(unsigned short *k0, unsigned short *k1, unsigned short *k2) {
    if (adxkey_init_cnt == 0) {
        ADXKEY_Init();
    }
    ADXKEY_GenerateKey(CRI_MW, 6, k0, k1, k2);
    return 0;
}
