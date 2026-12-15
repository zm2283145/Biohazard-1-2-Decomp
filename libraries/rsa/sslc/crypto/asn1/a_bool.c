// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > asn1 > a_bool.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (a_bool.c).
   i2d_ASN1_BOOLEAN: DER encoding of a BOOLEAN. */

/* crypto/asn1/a_bool.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 * See crypto/README for full SSLeay licensing terms.
 */
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/asn1/asn1_2.h"

/* ASN1err(ASN1_F_D2I_ASN1_BOOLEAN,ASN1_R_EXPECTING_A_BOOLEAN);
 * ASN1err(ASN1_F_D2I_ASN1_BOOLEAN,ASN1_R_BOOLEAN_IS_WRONG_LENGTH);
 */
// src: OPENBN ref/sslc-2.1.0/crypto/asn1/a_bool.c i2d_ASN1_BOOLEAN
int i2d_ASN1_BOOLEAN(a, pp)
int a;
unsigned char **pp;
{
    int r;
    unsigned char *p;

    r = ASN1_object_size(0, 1, V_ASN1_BOOLEAN);
    if (pp == NULL) {
        return (r);
    }
    p = *pp;

    ASN1_put_object(&p, 0, 1, V_ASN1_BOOLEAN, V_ASN1_UNIVERSAL);
    *(p++) = (unsigned char)a;
    *pp = p;
    return (r);
}
