// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9FA40.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_X509_NAME.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9FA40.c. */

typedef unsigned int size_t;

extern void *memcpy(void *, const void *, size_t);

typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;

typedef struct X509_name_st {
    unsigned char reserved_0000[8];
    int modified;
    BUF_MEM *bytes;
    unsigned char reserved_0010[8];
} X509_NAME;

extern int i2d_X509_NAME_entries(X509_NAME *a);

// src: PES6 src/overlays/https/func_00B9FA40.c func_00B9FA40
int i2d_X509_NAME(X509_NAME *a, unsigned char **pp) {
    int ret;
    if (a == ((void *)0)) {
        return 0;
    }
    if (a->modified) {
        ret = i2d_X509_NAME_entries(a);
        if (ret < 0) {
            return ret;
        }
    }
    ret = a->bytes->length;
    if (pp != ((void *)0)) {
        memcpy(*pp, a->bytes->data, ret);
        *pp += ret;
    }
    return ret;
}
