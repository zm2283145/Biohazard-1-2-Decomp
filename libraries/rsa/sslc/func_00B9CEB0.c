// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9CEB0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: d2i_ASN1_BOOLEAN.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9CEB0.c. */

#include "nethttp/sslc/err.h"

extern int ASN1_get_object(unsigned char **pp, long *plength, int *ptag, int *pclass, long omax);

// src: PES6 src/overlays/https/func_00B9CEB0.c func_00B9CEB0
int d2i_ASN1_BOOLEAN(int *a, unsigned char **pp, long length) {
    int ret = -1;
    unsigned char *p;
    long len;
    int inf;
    int tag;
    int xclass;
    int i = 0;
    p = *pp;
    inf = ASN1_get_object(&p, &len, &tag, &xclass, length);
    if (inf & 0x80) {
        i = 101;
        goto err;
    }
    if (tag != 1) {
        i = 117;
        goto err;
    }
    if (len != 1) {
        i = 108;
        goto err;
    }
    ret = (int)(*(p++));
    if (a != ((void *)0)) {
        *a = ret;
    }
    *pp = p;
    return ret;
err:
    ERR_put_error(13, 125, i, (void *)0, 0);

    return ret;
}
