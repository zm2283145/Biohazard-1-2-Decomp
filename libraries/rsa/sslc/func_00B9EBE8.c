// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9EBE8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: d2i_ASN1_UTCTIME.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9EBE8.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/asn1.h"

extern void ASN1_STRING_free(ASN1_STRING *a);

extern ASN1_STRING *d2i_ASN1_bytes(ASN1_STRING **a, unsigned char **pp, long length, int Ptag, int Pclass);

extern int ASN1_UTCTIME_check(ASN1_STRING *d);

// src: PES6 src/overlays/https/func_00B9EBE8.c func_00B9EBE8
ASN1_STRING *d2i_ASN1_UTCTIME(ASN1_STRING **a, unsigned char **pp, long length) {
    ASN1_STRING *ret = (void *)0;
    ret = (ASN1_STRING *)d2i_ASN1_bytes((ASN1_STRING **)a, pp, length, 23, 0x00);
    if (ret == ((void *)0)) {
        ERR_put_error(13, 135, 4, (void *)0, 0);
        return (void *)0;
    }
    if (!ASN1_UTCTIME_check(ret)) {
        ERR_put_error(13, 135, 123, (void *)0, 0);
        goto err;
    }
    return ret;
err:
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        ASN1_STRING_free((ASN1_STRING *)ret);
    }

    return (void *)0;
}
