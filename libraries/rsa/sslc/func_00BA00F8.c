// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA00F8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: d2i_ASN1_OCTET_STRING.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA00F8.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/asn1.h"

extern ASN1_STRING *d2i_ASN1_bytes(ASN1_STRING **a, unsigned char **pp, long length, int Ptag, int Pclass);

// src: PES6 src/overlays/https/func_00BA00F8.c func_00BA00F8
ASN1_STRING *d2i_ASN1_OCTET_STRING(ASN1_STRING **a, unsigned char **pp, long length) {
    ASN1_STRING *ret = (void *)0;
    ret = (ASN1_STRING *)d2i_ASN1_bytes((ASN1_STRING **)a, pp, length, 4, 0x00);
    if (ret == ((void *)0)) {
        ERR_put_error(13, 130, 4, (void *)0, 0);
        return (void *)0;
    }
    return ret;
}
