// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > asn1 > a_octet.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (a_octet.c).
   i2d_ASN1_OCTET_STRING: DER encoding of an OCTET STRING. */

/* crypto/asn1/a_octet.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 * See crypto/README for full SSLeay licensing terms.
 */
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/asn1/asn1_2.h"

/* ASN1err(ASN1_F_D2I_ASN1_OCTET_STRING,ASN1_R_EXPECTING_AN_OCTET_STRING);
 */
// src: OPENBN ref/sslc-2.1.0/crypto/asn1/a_octet.c i2d_ASN1_OCTET_STRING
int i2d_ASN1_OCTET_STRING(a, pp)
ASN1_OCTET_STRING *a;
unsigned char **pp;
{
    return (i2d_ASN1_bytes((ASN1_STRING *)a, pp, V_ASN1_OCTET_STRING, V_ASN1_UNIVERSAL));
}
