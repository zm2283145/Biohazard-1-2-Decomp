// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BCD1C8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_library_evp_setup: registers the ciphers and digests SSL uses, with their SSL 2 and SSL 3 aliases, and enables
   DSA, DH and RSA.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD1C8.c. */

#include "http/m2c.h"

extern s32 SSL_enable_DH(void);

extern void SSL_enable_DSA(void);

extern s32 *EVP_des_ede3_cbc(void);

extern s32 *EVP_des_cbc(void);

extern s32 *EVP_rc2_cbc(void);

extern s32 *EVP_rc4(void);

M2C_UNK EVP_OBJ_add_cipher(s32);

M2C_UNK EVP_OBJ_add_digest(s32);

M2C_UNK EVP_OBJ_add_digest_alias(M2C_UNK *, M2C_UNK *);

extern s32 *EVP_dss1(void);

extern s32 *EVP_md2(void);

extern s32 *EVP_md5(void);

extern s32 *EVP_sha1(void);

extern void SSL_enable_RSA(void);

M2C_UNK SSL_feature_set(M2C_UNK);


extern char D_0071DEE8[];

extern char D_0071DEF8[];

extern char D_0071DF08[];

char D_0071DEE0[48] =
    "MD5\0\0\0\0\0"
    "ssl2-md5\0\0\0\0\0\0\0\0"
    "ssl3-md5\0\0\0\0\0\0\0\0"
    "SHA1";

char D_0071DF10[16] = "ssl3-sha1";

// src: PES6 src/overlays/https/func_00BCD1C8.c func_00BCD1C8
s32 SSL_library_evp_setup(void) {
    EVP_OBJ_add_cipher(EVP_des_cbc());
    EVP_OBJ_add_cipher(EVP_des_ede3_cbc());
    EVP_OBJ_add_cipher(EVP_rc4());
    EVP_OBJ_add_cipher(EVP_rc2_cbc());
    EVP_OBJ_add_digest(EVP_md2());
    EVP_OBJ_add_digest(EVP_md5());
    EVP_OBJ_add_digest_alias(((void *)D_0071DEE0 /* "MD5" */), ((void *)D_0071DEE8 /* "ssl2-md5" */));
    EVP_OBJ_add_digest_alias(((void *)D_0071DEE0 /* "MD5" */), ((void *)D_0071DEF8 /* "ssl3-md5" */));
    EVP_OBJ_add_digest(EVP_sha1());
    EVP_OBJ_add_digest_alias(((void *)D_0071DF08 /* "SHA1" */), ((void *)D_0071DF10 /* "ssl3-sha1" */));
    EVP_OBJ_add_digest(EVP_dss1());
    SSL_enable_DSA();
    SSL_feature_set(2);
    SSL_enable_DH();
    SSL_feature_set(1);
    SSL_enable_RSA();
    return 1;
}
