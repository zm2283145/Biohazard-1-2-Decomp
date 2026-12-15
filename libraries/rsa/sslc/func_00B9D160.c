// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00B9D160.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_ASN1_bytes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9D160.c. */

typedef unsigned int size_t;

extern void *memcpy(void *, const void *, size_t);

typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
} ASN1_STRING;

extern int i2d_ASN1_BIT_STRING(ASN1_STRING *a, unsigned char **pp);

extern void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass);

extern int ASN1_object_size(int constructed, int length, int tag);

// src: PES6 src/overlays/https/func_00B9D160.c func_00B9D160
int i2d_ASN1_bytes(ASN1_STRING *a, unsigned char **pp, int tag, int xclass) {
    int ret;
    int r;
    int constructed;
    unsigned char *p;
    if (a == ((void *)0)) {
        return 0;
    }
    if (tag == 3) {
        return i2d_ASN1_BIT_STRING(a, pp);
    }
    ret = a->length;
    r = ASN1_object_size(0, ret, tag);
    if (pp == ((void *)0)) {
        return r;
    }
    p = *pp;
    if ((tag == 16) || (tag == 17)) {
        constructed = 1;
    } else {
        constructed = 0;
    }
    ASN1_put_object(&p, constructed, ret, tag, xclass);
    memcpy(p, a->data, a->length);
    p += a->length;
    *pp = p;
    return r;
}
