// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > s2_clnt_set_certificate.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s2_clnt.c).
   ssl2_set_certificate: decodes and verifies the server's certificate and stores it in a new certificate set on the
   session. */

/* ssl/s2_clnt.c */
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
#include "ssl/crypto/rand/rand_2.h"
#include "ssl/crypto/buffer/buffer.h"
#include "nethttp/sslc-2.1.0/crypto/objects/objects.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#include "nethttp/sslc-2.1.0/crypto/evp/evp.h"
#include "rcom/r_rand.h"
#ifndef NOPROTO
#else
#endif
#line 799 /* the line number is part of the binary */

/* loads in the certificate from the server */
// src: OPENBN ref/sslc-2.1.0/ssl/s2_clnt.c ssl2_set_certificate
#line 952

int ssl2_set_certificate(s, type, len, data)
SSL *s;
int type;
int len;
unsigned char *data;
{
    STACK *sk = NULL;
    EVP_PKEY *pkey = NULL;
    CERT *c = NULL;
    int i;
    X509 *x509 = NULL;
    int ret = 0;
    void (*cb)() = NULL;
    void *cbarg = NULL;

    if (s->alert_info_cb != NULL) {
        cb = s->alert_info_cb;
        cbarg = s->alert_info_cb_arg;
    } else if (s->ctx->ctx_alert_info_cb != NULL) {
        cb = s->ctx->ctx_alert_info_cb;
        cbarg = s->ctx->ctx_alert_info_cb_arg;
    }

    x509 = SSLCERT_from_binary(NULL, &data, len);
    if (x509 == NULL) {
        if (cb != NULL) {
            cb(s, 16388, 0, cbarg);
        }
        SSLerr(126, 2059);
        goto err;
    }

    if (((sk = sk_new(NULL)) == NULL) || (!sk_push(sk, (char *)x509))) {
        if (cb != NULL) {
            cb(s, 16388, 0, cbarg);
        }
        SSLerr(126, 33);
        goto err;
    }

    i = ssl_verify_cert_chain(s, sk);

    if ((s->verify_mode != SSL_VERIFY_NONE) && (!i)) {
        if (cb != NULL) {
            cb(s, 16388, 0, cbarg);
        }
        SSLerr(126, 134);
        goto err;
    }

    /* cert for ssl */
    c = ssl_cert_new();
    if (c == NULL) {
        ret = -1;
        goto err;
    }

    /* cert for session */
    if (s->session->cert) {
        ssl_cert_free(s->session->cert);
    }
    s->session->cert = c;

/*  c->cert_type=type; */

    c->pkeys[SSL_PKEY_RSA_ENC].x509 = x509;
    c->key = &(c->pkeys[SSL_PKEY_RSA_ENC]);

    pkey = SSLCERT_get_pubkey(x509);
    x509 = NULL;
    if (pkey == NULL) {
        if (cb != NULL) {
            cb(s, 16388, 0, cbarg);
        }
        SSLerr(126, 237);
        goto err;
    }
    if (pkey->type != EVP_PKEY_RSA) {
        if (cb != NULL) {
            cb(s, 16388, 0, cbarg);
        }
        SSLerr(126, 210);
        goto err;
    }

    if (!ssl_set_cert_type(c, SSL2_CT_X509_CERTIFICATE)) {
        goto err;
    }
    ret = 1;
err:
    if (sk != NULL) {
        sk_free(sk);
    }
    if (x509 != NULL) {
        SSLCERT_free(x509);
    }
    return (ret);
}

#line 1016 /* the line number is part of the binary */
