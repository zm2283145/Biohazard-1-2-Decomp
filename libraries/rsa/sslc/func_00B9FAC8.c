// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9FAC8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_X509_NAME_entries.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9FAC8.c. */

#include "nethttp/sslc/stack.h"
#include "nethttp/sslc/asn1.h"

typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;

extern int BUF_MEM_grow(BUF_MEM *str, int len);

typedef struct X509_name_entry_st {
    unsigned char reserved_0000[12];
    int set;
    int size;
} X509_NAME_ENTRY;

typedef struct X509_name_st {
    unsigned char reserved_0000[4];
    STACK *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned char reserved_0010[8];
} X509_NAME;

extern int i2d_X509_NAME_ENTRY(X509_NAME_ENTRY *a, unsigned char **pp);

// src: PES6 src/overlays/https/func_00B9FAC8.c func_00B9FAC8
int i2d_X509_NAME_entries(X509_NAME *a) {
    X509_NAME_ENTRY *ne;
    X509_NAME_ENTRY *fe = (void *)0;
    STACK *sk;
    BUF_MEM *buf = (void *)0;
    int set = 0;
    int r;
    int ret = 0;
    int i;
    unsigned char *p;
    int size = 0;
    sk = a->entries;
    for (i = 0; i < sk->num; i++) {
        ne = (X509_NAME_ENTRY *)sk->data[i];
        if (fe == ((void *)0)) {
            fe = ne;
            size = 0;
        }
        if (ne->set != set) {
            ret += ASN1_object_size(1, size, 17);
            fe->size = size;
            fe = ne;
            size = 0;
            set = ne->set;
        }
        size += i2d_X509_NAME_ENTRY(ne, (void *)0);
    }

    ret += ASN1_object_size(1, size, 17);
    if (fe != ((void *)0)) {
        fe->size = size;
    }
    r = ASN1_object_size(1, ret, 16);
    buf = a->bytes;
    if (!BUF_MEM_grow(buf, r)) {
        goto err;
    }
    p = (unsigned char *)buf->data;
    ASN1_put_object(&p, 1, ret, 16, 0x00);
    set = -1;
    for (i = 0; i < sk->num; i++) {
        ne = (X509_NAME_ENTRY *)sk->data[i];
        if (set != ne->set) {
            set = ne->set;
            ASN1_put_object(&p, 1, ne->size, 17, 0x00);
        }
        i2d_X509_NAME_ENTRY(ne, &p);
    }

    a->modified = 0;
    return r;
err:
    return -1;
}
