/* BOTH GAMES | libraries > rsa > sslc > packs.c */
/* NETHTTP.BIN: SSL-C's EVP_CIPHER_nid, built byte for byte like Monster Hunter 2's Pack_Count (the first word of what
   it is given).
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/packs.c. */

/* a cipher method, as far as this reaches it */
typedef struct {
    /* 0x00 */ int nid;
} EVP_CIPHER;

// src: MH2 0x003362E0
// src: MH1-SYM dnas_net 0x00A2AD28
int EVP_CIPHER_nid(const EVP_CIPHER *cipher) {
    return cipher->nid;
}
