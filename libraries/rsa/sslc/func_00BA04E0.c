// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA04E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_ASN1_TYPE.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA04E0.c. */

#include "http/ssleay_091b_types.h"

extern void *memcpy(void *, const void *, size_t);

extern int i2d_ASN1_OBJECT(ASN1_OBJECT *a, unsigned char **pp);

extern int i2d_ASN1_BIT_STRING(ASN1_STRING *a, unsigned char **pp);

extern int i2d_ASN1_INTEGER(ASN1_STRING *a, unsigned char **pp);

extern int i2d_ASN1_OCTET_STRING(ASN1_STRING *a, unsigned char **pp);

extern int i2d_ASN1_UTCTIME(ASN1_STRING *a, unsigned char **pp);

extern int i2d_ASN1_bytes(ASN1_STRING *a, unsigned char **pp, int tag, int xclass);

extern void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass);

// src: PES6 src/overlays/https/func_00BA04E0.c func_00BA04E0
int i2d_ASN1_TYPE(ASN1_TYPE *a, unsigned char **pp) {
    int r = 0;
    if (a == 0) {
        return 0;
    }
    switch (a->type) {
    case 5:
        if (pp != 0) {
            ASN1_put_object(pp, 0, 0, 5, 0x00);
        }
        r = 2;
        break;

    case 2:

    case 2 + 0x100:
        r = i2d_ASN1_INTEGER(a->value.integer, pp);
        break;

    case 3:
        r = i2d_ASN1_BIT_STRING(a->value.bit_string, pp);
        break;

    case 4:
        r = i2d_ASN1_OCTET_STRING(a->value.octet_string, pp);
        break;

    case 6:
        r = i2d_ASN1_OBJECT(a->value.object, pp);
        break;

    case 19:
        r = i2d_ASN1_bytes((ASN1_STRING *)a->value.printablestring, pp, 19, 0x00);
        break;

    case 20:
        r = i2d_ASN1_bytes((ASN1_STRING *)a->value.t61string, pp, 20, 0x00);
        break;

    case 22:
        r = i2d_ASN1_bytes((ASN1_STRING *)a->value.ia5string, pp, 22, 0x00);
        break;

    case 27:
        r = i2d_ASN1_bytes((ASN1_STRING *)a->value.generalstring, pp, 27, 0x00);
        break;

    case 28:
        r = i2d_ASN1_bytes((ASN1_STRING *)a->value.universalstring, pp, 28, 0x00);
        break;

    case 30:
        r = i2d_ASN1_bytes((ASN1_STRING *)a->value.bmpstring, pp, 30, 0x00);
        break;

    case 23:
        r = i2d_ASN1_UTCTIME(a->value.utctime, pp);
        break;

    case 17:

    case 16:
        if (a->value.set == 0) {
            r = 0;
        } else {
            r = a->value.set->length;
            if (pp != 0) {
                memcpy(*pp, a->value.set->data, r);
                *pp += r;
            }
        }
        break;
    }

    return r;
}
