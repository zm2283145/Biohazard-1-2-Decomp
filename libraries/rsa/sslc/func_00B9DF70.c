// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9DF70.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_INTEGER_get.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9DF70.c. */

#include "http/ssleay_091b_types.h"
#define V_ASN1_INTEGER 2
#define V_ASN1_NEG_INTEGER 0x102

// src: PES6 src/overlays/https/func_00B9DF70.c func_00B9DF70
long ASN1_INTEGER_get(const ASN1_STRING *value) {
    int negative = 0;
    unsigned int i;
    long result = 0;
    if (!value) {
        return 0;
    }
    i = value->type;
    if (i == V_ASN1_NEG_INTEGER) {
        negative = 1;
    } else if (i != V_ASN1_INTEGER) {
        return 0;
    }
    if (value->length > sizeof(long)) {
        return 0xffffffffL;
    }
    if (!value->data) {
        return 0;
    }
    for (i = 0; i < value->length; i++) {
        result <<= 8;
        result |= (unsigned char)value->data[i];
    }
    if (negative) {
        result = -result;
    }
    return result;
}
