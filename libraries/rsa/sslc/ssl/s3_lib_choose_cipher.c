// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > s3_lib_choose_cipher.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_lib.c).
   ssl3_choose_cipher: the first of the offered ciphers that the certificates allow and the preference list holds. */

/* ssl/s3_lib.c */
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
#include "nethttp/sslc-2.1.0/crypto/objects/objects.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#ifndef NOPROTO
#else
#endif
#line 467 /* the line number is part of the binary */
#line 683 /* the line number is part of the binary */
#line 729 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s3_lib.c ssl3_choose_cipher
SSL_CIPHER *ssl3_choose_cipher(s, have, pref)
SSL *s;
STACK *have, *pref;
{
    SSL_CIPHER *c, *ret = NULL;
    int i, j, ok;
    CERT *cert;
    unsigned long alg, mask, emask;

    /* Lets see which ciphers we can supported */
    if (s->cert != NULL) {
        cert = s->cert;
    } else {
        cert = s->ctx->default_cert;
    }

    ssl_set_cert_masks(cert);
    mask = cert->mask;
    emask = cert->export_mask;

    sk_set_cmp_func(pref, ssl_cipher_ptr_id_cmp);

    for (i = 0; i < sk_num(have); i++) {
        c = (SSL_CIPHER *)sk_value(have, i);
        alg = c->algorithms & (SSL_MKEY_MASK | SSL_AUTH_MASK);
        if (c->algorithms & SSL_EXPORT) {
            ok = ((alg & emask) == alg) ? 1 : 0;
#ifdef CIPHER_DEBUG
            printf("%d:[%08lX:%08lX]%s\n", ok, alg, mask, c->name);
#endif
        } else {
            ok = ((alg & mask) == alg) ? 1 : 0;
#ifdef CIPHER_DEBUG
            printf("%d:[%08lX:%08lX]%s\n", ok, alg, mask, c->name);
#endif
        }

        if (!ok) {
            continue;
        }

        j = sk_find(pref, (char *)c);
        if (j >= 0) {
            ret = (SSL_CIPHER *)sk_value(pref, j);
            break;
        }
    }
    return (ret);
}
