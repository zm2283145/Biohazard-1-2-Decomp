// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BBA280.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_PKEY_bits: the key size in bits: the RSA modulus or the DSA prime.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA280.c. */

typedef struct bignum_st BIGNUM;

extern int BN_num_bits(BIGNUM *a);

typedef struct rsa_st RSA;

typedef struct dsa_st {
    unsigned char reserved_00[12];
    BIGNUM *p;
    unsigned char reserved_10[28];
} DSA;

typedef struct evp_pkey_st {
    int type;
    unsigned char reserved_04[8];
    union {
        char *ptr;
        struct rsa_st *rsa;
        struct dsa_st *dsa;
        struct dh_st *dh;
    } pkey;
    unsigned char reserved_10[8];
} EVP_PKEY;

extern int RSA_size(RSA *);

// src: PES6 src/overlays/https/func_00BBA280.c func_00BBA280
int EVP_PKEY_bits(EVP_PKEY *pkey) {
    if (pkey->type == 6) {
        return RSA_size(pkey->pkey.rsa) * 8;
    } else if (pkey->type == 116) {
        return BN_num_bits(pkey->pkey.dsa->p);
    }
    return 0;
}
