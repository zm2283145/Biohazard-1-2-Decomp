// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > EVP_CIPHER_iv_length.c */
/* NETHTTP.BIN: SSL-C's EVP_CIPHER_iv_length.
   The bytes are those of CRI accessors; the layouts are only what these read.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */

typedef struct {
    /* 0x00 */ int nid;
    /* 0x04 */ int block_size;
    /* 0x08 */ int key_len;
    /* 0x0C */ int iv_len;
} EVP_CIPHER;

// src: DW4 src/cri/adxt.c ADXT_GetRna
int EVP_CIPHER_iv_length(const EVP_CIPHER *cipher) {
    return cipher->iv_len;
}
