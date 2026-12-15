// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9DB88.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_ASN1_INTEGER.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9DB88.c. */

#include "http/ssleay_091b_types.h"

extern void *memcpy(void *, const void *, size_t);

extern void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass);

extern int ASN1_object_size(int constructed, int length, int tag);

/* @bug: a negative value is negated byte by byte, one added to each, so more than one byte encodes wrongly (as
   SSLeay 0.9.1b does). */
// src: PES6 src/overlays/https/func_00B9DB88.c func_00B9DB88
int i2d_ASN1_INTEGER(ASN1_STRING *a, unsigned char **pp) {
    int pad = 0;
    int ret;
    int r;
    int i;
    int t;
    unsigned char *p;
    unsigned char *pt;
    unsigned char *n;
    unsigned char pb = 0;
    if ((a == 0) || (a->data == 0)) {
        return 0;
    }
    t = a->type;
    if (a->length == 0) {
        ret = 1;
    } else {
        ret = a->length;
        i = a->data[0];
        if ((t == 2) && (i > 127)) {
            pad = 1;
            pb = 0;
        } else if ((t == (2 + 0x100)) && (i > 128)) {
            pad = 1;
            pb = 0xFF;
        }
        ret += pad;
    }
    r = ASN1_object_size(0, ret, 2);
    if (pp == 0) {
        return r;
    }
    p = *pp;
    ASN1_put_object(&p, 0, ret, 2, 0x00);
    if (pad) {
        *(p++) = pb;
    }
    if (a->length == 0) {
        *(p++) = 0;
    } else if (t == 2) {
        memcpy(p, a->data, (unsigned int)a->length);
        p += a->length;
    } else {
        n = a->data;
        pt = p;
        for (i = a->length; i > 0; i--) {
            *(p++) = ((*(n++)) ^ 0xFF) + 1;
        }

        if (!pad) {
            *pt |= 0x80;
        }
    }
    *pp = p;
    return r;
}
