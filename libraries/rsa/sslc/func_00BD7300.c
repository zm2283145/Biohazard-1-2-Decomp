// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BD7300.c */
/* NETHTTP.BIN: library code: load_ciphers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD7300.c. */

#include "http/m2c.h"

s32 EVP_OBJ_get_cipherbyname(M2C_UNK *);

s32 EVP_OBJ_get_digestbyname(M2C_UNK *);

extern char ssl_cipher_methods[];

extern char ssl_digest_methods[];

extern s32 init_ciphers;

extern char D_0071F348[];

extern char D_0071F350[];

extern char D_0071F378[];


extern char D_0071F408[];

extern char D_0071F418[];

char D_0071F400[32] =
    "DES-CBC\0"
    "DES-EDE3-CBC\0\0\0\0"
    "RC2-CBC";

char D_0071F420[16] = "IDEA-CBC";

// src: PES6 src/overlays/https/func_00BD7300.c func_00BD7300
void load_ciphers(void) {
    init_ciphers = 0;
    ((s32 *)ssl_cipher_methods)[0] = EVP_OBJ_get_cipherbyname(((void *)D_0071F400));
    ((s32 *)ssl_cipher_methods)[1] = EVP_OBJ_get_cipherbyname(((void *)D_0071F408));
    ((s32 *)ssl_cipher_methods)[2] = EVP_OBJ_get_cipherbyname(((void *)D_0071F378));
    ((s32 *)ssl_cipher_methods)[3] = EVP_OBJ_get_cipherbyname(((void *)D_0071F418));
    ((s32 *)ssl_cipher_methods)[4] = EVP_OBJ_get_cipherbyname(((void *)D_0071F420));
    ((s32 *)ssl_digest_methods)[0] = EVP_OBJ_get_digestbyname(((void *)D_0071F350));
    ((s32 *)ssl_digest_methods)[1] = EVP_OBJ_get_digestbyname(((void *)D_0071F348));
}
