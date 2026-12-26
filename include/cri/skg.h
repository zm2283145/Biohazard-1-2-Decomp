#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* CRI SKG: the three 16-bit ADX decryption keys derived from a key string, and the SKG error callback;
 * src/cri/skg.c. */
#ifndef DW4_CRI_SKG_H
#define DW4_CRI_SKG_H

#ifdef __cplusplus
extern "C" {
#endif

/* The SKG table: entries 256, 512 and 768 start the three keys, entries 128 + c weigh character c. */
#define SKG_TBL_NUM 1024

typedef void (*SkgErrFunc)(void *obj, const char *msg);

extern const short skg_tbl[SKG_TBL_NUM];

int SKG_NopFunc(void);
int SKG_EntryErrFunc(SkgErrFunc func, void *obj);
int SKG_CallErrFunc(const char *msg);
int increment_adxb_key_module_reference_word_without_setup(void);
int SKG_Finish(void);
int SKG_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1, unsigned short *k2);
int derive_default_adxb_key_triple_from_six_owned_cri_mw_bytes(unsigned short *k0, unsigned short *k1, unsigned short *k2);
int SKG_GetNextKey(unsigned short *seed, unsigned short *mul, unsigned short *add);

#ifdef __cplusplus
}
#endif

#endif

#else
/* CRI SKG: the three 16-bit ADX decryption keys derived from a key string, and the SKG error callback;
 * src/cri/skg.c. */
#ifndef DW4_CRI_SKG_H
#define DW4_CRI_SKG_H

#ifdef __cplusplus
extern "C" {
#endif

/* The SKG table: entries 256, 512 and 768 start the three keys, entries 128 + c weigh character c. */
#define SKG_TBL_NUM 1024

typedef void (*SkgErrFunc)(void *obj, int arg);

extern const short skg_tbl[SKG_TBL_NUM];

int SKG_NopFunc(void);
int SKG_EntryErrFunc(SkgErrFunc func, void *obj);
int SKG_CallErrFunc(int arg);
int SKG_Init(void);
int SKG_Finish(void);
int SKG_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1, unsigned short *k2);
int SKG_GetDefKey(unsigned short *k0, unsigned short *k1, unsigned short *k2);
int SKG_GetNextKey(unsigned short *seed, unsigned short *mul, unsigned short *add);

#ifdef __cplusplus
}
#endif

#endif

#endif
