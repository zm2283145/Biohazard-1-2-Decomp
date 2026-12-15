// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > asn1 > a_type.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (a_type.c).
   ASN1_TYPE_get: the type of a value that holds one, else 0. */

/* crypto/asn1/a_type.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 * See crypto/README for full SSLeay licensing terms.
 */
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/asn1/asn1_mac_2.h"
#line 11 /* the line number is part of the binary */
#ifndef NOPROTO
#else
#endif

/* ASN1err(ASN1_F_ASN1_TYPE_NEW,ASN1_R_ERROR_STACK);
 * ASN1err(ASN1_F_D2I_ASN1_BYTES,ASN1_R_ERROR_STACK);
 * ASN1err(ASN1_F_D2I_ASN1_BYTES,ASN1_R_WRONG_TAG);
 * ASN1err(ASN1_F_ASN1_COLLATE_PRIMATIVE,ASN1_R_WRONG_TAG);
 */
// src: OPENBN ref/sslc-2.1.0/crypto/asn1/a_type.c ASN1_TYPE_get
int ASN1_TYPE_get(a)
ASN1_TYPE *a;
{
    if (a->value.ptr != NULL) {
        return (a->type);
    } else {
        return (0);
    }
}
