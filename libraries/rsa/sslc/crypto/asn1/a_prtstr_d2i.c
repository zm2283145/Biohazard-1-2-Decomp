// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > asn1 > a_prtstr_d2i.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (a_prtstr_d2i.c).
   d2i_ASN1_PRINTABLESTRING: decodes a PrintableString. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/asn1/asn1_2.h"

// src: OPENBN ref/sslc-2.1.0/crypto/asn1/a_prtstr_d2i.c d2i_ASN1_PRINTABLESTRING
ASN1_PRINTABLESTRING *d2i_ASN1_PRINTABLESTRING(a, pp, l)
ASN1_PRINTABLESTRING **a;
unsigned char **pp;
long l;
{
    return (M_d2i_ASN1_PRINTABLESTRING(a, pp, l));
}
