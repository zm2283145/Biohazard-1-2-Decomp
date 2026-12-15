// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9EFB0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_get_object.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9EFB0.c. */

#include "nethttp/sslc/err.h"

extern int asn1_get_length(unsigned char **pp, int *inf, long *rl, int max);

// src: PES6 src/overlays/https/func_00B9EFB0.c func_00B9EFB0
int ASN1_get_object(unsigned char **pp, long *plength, int *ptag, int *pclass, long omax) {
    int i;
    int ret;
    long l;
    unsigned char *p = *pp;
    int tag;
    int xclass;
    int inf;
    long max = omax;
    if (!max) {
        goto err;
    }
    ret = (*p) & 0x20;
    xclass = (*p) & 0xc0;
    i = (*p) & 0x1f;
    if (i == 0x1f) {
        p++;
        if ((--max) == 0) {
            goto err;
        }
        l = 0;
        while ((*p) & 0x80) {
            l <<= 7L;
            l |= (*(p++)) & 0x7f;
            if ((--max) == 0) {
                goto err;
            }
        }

        l <<= 7L;
        l |= (*(p++)) & 0x7f;
        tag = (int)l;
    } else {
        tag = i;
        p++;
        if ((--max) == 0) {
            goto err;
        }
    }
    *ptag = tag;
    *pclass = xclass;
    if (!asn1_get_length(&p, &inf, plength, (int)max)) {
        goto err;
    }
    *pp = p;
    return ret | inf;
err:
    ERR_put_error(13, 107, 120, (void *)0, 0);

    return 0x80;
}
