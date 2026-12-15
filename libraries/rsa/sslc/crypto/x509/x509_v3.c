// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > x509 > x509_v3.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (x509_v3.c).
   Extension list size, extension accessors and the compare function of the extension method table. */

/* crypto/x509/x509_v3.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 *
 * This package is an SSL implementation written
 * by Eric Young (eay@cryptsoft.com).
 * The implementation was written so as to conform with Netscapes SSL.
 *
 * This library is free for commercial and non-commercial use as long as
 * the following conditions are aheared to.  The following conditions
 * apply to all code found in this distribution, be it the RC4, RSA,
 * lhash, DES, etc., code; not just the SSL code.  The SSL documentation
 * included with this distribution is covered by the same copyright terms
 * except that the holder is Tim Hudson (tjh@cryptsoft.com).
 *
 * Copyright remains Eric Young's, and as such any Copyright notices in
 * the code are not to be removed.
 * If this package is used in a product, Eric Young should be given attribution
 * as the author of the parts of the library used.
 * This can be in the form of a textual message at program startup or
 * in documentation (online or textual) provided with the package.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *    "This product includes cryptographic software written by
 *     Eric Young (eay@cryptsoft.com)"
 *    The word 'cryptographic' can be left out if the rouines from the library
 *    being used are not cryptographic related :-).
 * 4. If you include any Windows specific code (or a derivative thereof) from
 *    the apps directory (application code) you must include an acknowledgement:
 *    "This product includes software written by Tim Hudson (tjh@cryptsoft.com)"
 *
 * THIS SOFTWARE IS PROVIDED BY ERIC YOUNG ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 * The licence and distribution terms for any publically available version or
 * derivative of this code cannot be changed.  i.e. this code cannot simply be
 * copied and put under another distribution licence
 * [including the GNU Public Licence.]
 */
#include <stdio.h>
#include "ssl/crypto/stack/stack_2.h"
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/asn1/asn1_2.h"
#include "ssl/crypto/objects/objects_2.h"
#include "ssl/crypto/evp/evp_2.h"
#include "ssl/crypto/x509/x509_2.h"
#line 21 /* the line number is part of the binary */
#ifndef NOPROTO

int xem_cmp(X509_EXTENSION_METHOD **a, X509_EXTENSION_METHOD **b);

#else

int xem_cmp();

#endif

// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_v3.c X509v3_get_ext_count
int X509v3_get_ext_count(x)
STACK *x;
{
    if (x == NULL) {
        return (0);
    }
    return (sk_num(x));
}

// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_v3.c X509_EXTENSION_get_object
ASN1_OBJECT *X509_EXTENSION_get_object(ex)
X509_EXTENSION *ex;
{
    if (ex == NULL) {
        return (NULL);
    }
    return (ex->object);
}

// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_v3.c X509_EXTENSION_get_data
ASN1_OCTET_STRING *X509_EXTENSION_get_data(ex)
X509_EXTENSION *ex;
{
    if (ex == NULL) {
        return (NULL);
    }
    return (ex->value);
}

// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_v3.c X509_EXTENSION_get_critical
int X509_EXTENSION_get_critical(ex)
X509_EXTENSION *ex;
{
    if (ex == NULL) {
        return (0);
    }
    return (ex->critical);
}

// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_v3.c xem_cmp
int xem_cmp(a, b)
X509_EXTENSION_METHOD **a, **b;
{
    return ((*a)->nid - (*b)->nid);
}
