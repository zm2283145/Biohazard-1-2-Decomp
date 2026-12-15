// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > s3_lib_ctx_ctrl.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_lib.c).
   ssl3_ctx_ctrl: the SSL 3 context controls: temporary RSA and DH keys by export length, and extra chain
   certificates. */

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

/* the donor headers' and sources' names for these */
#define ssl3_set_tmp_dh set_dh
#define ssl3_set_tmp_rsa set_rsa
#include <stdio.h>
#include "nethttp/sslc-2.1.0/crypto/objects/objects.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#ifndef NOPROTO

int ssl3_set_tmp_dh(DH **pp, DH *dh);

int ssl3_set_tmp_rsa(RSA **pp, RSA *rsa);

#else

int ssl3_set_tmp_dh();

int ssl3_set_tmp_rsa();

#endif
#line 467 /* the line number is part of the binary */
#line 683 /* the line number is part of the binary */

int ssl3_set_tmp_dh();

int ssl3_set_tmp_rsa();

#line 729 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s3_lib.c ssl3_ctx_ctrl
#line 700

long ssl3_ctx_ctrl(ctx, cmd, larg, parg)
SSL_CTX *ctx;
int cmd;
long larg;
char *parg;
{
    CERT *cert;

    cert = ctx->default_cert;

    switch (cmd) {
    case SSL_CTRL_NEED_TMP_RSA:
    case SSL_CTRL_RCOM_NEED_TMP_RSA_ALT:
        if ((cert->rsa_tmp_b == NULL) && ((cert->pkeys[SSL_PKEY_RSA_ENC].privatekey == NULL) ||
                                          (SSL_EVP_PKEY_size(cert->pkeys[SSL_PKEY_RSA_ENC].privatekey) > (512 / 8)))) {
            return (1);
        } else {
            return (0);
        }
    case SSL_CTRL_RCOM_NEED_TMP_RSA_C:
        if ((cert->rsa_tmp_c == NULL) && ((cert->pkeys[SSL_PKEY_RSA_ENC].privatekey == NULL) ||
                                          (SSL_EVP_PKEY_size(cert->pkeys[SSL_PKEY_RSA_ENC].privatekey) > (1024 / 8)))) {
            return (1);
        } else {
            return (0);
        }
    case SSL_CTRL_SET_TMP_RSA:
    case SSL_CTRL_RCOM_SET_TMP_RSA_ALT: {
        RSA *rsa;
        int bits;

        if (parg == NULL) {
            SSLerr(217, ERR_R_PASSED_NULL_PARAMETER);
            return (0);
        }
        rsa = (RSA *)parg;
        bits = RSA_size(rsa) * 8;
        if (bits < 513) {
            if (!ssl3_set_tmp_rsa(&(cert->rsa_tmp_b), rsa)) {
                return (0);
            }
            if (cert->rsa_tmp == NULL) {
                if (!ssl3_set_tmp_rsa(&(cert->rsa_tmp), rsa)) {
                    return (0);
                }
            }
        } else {
            if (!ssl3_set_tmp_rsa(&(cert->rsa_tmp), rsa)) {
                return (0);
            }
        }
        return (1);
    }
    case SSL_CTRL_RCOM_SET_TMP_RSA_C: {
        RSA *rsa;
        if (parg == NULL) {
            SSLerr(217, ERR_R_PASSED_NULL_PARAMETER);
            return (0);
        }
        rsa = (RSA *)parg;
        if (!ssl3_set_tmp_rsa(&(cert->rsa_tmp_c), rsa)) {
            return (0);
        }
        return (1);
    }
    case SSL_CTRL_SET_TMP_RSA_CB:
        cert->rsa_tmp_cb = (RSA * (*)()) parg;
        break;
    case SSL_CTRL_SET_TMP_DH: {
        DH *dh;
        int bits;

        if (parg == NULL) {
            SSLerr(217, ERR_R_PASSED_NULL_PARAMETER);
            return (0);
        }
        dh = (DH *)parg;
        bits = DH_size(dh) * 8;
        if (bits < 513) {
            if (!ssl3_set_tmp_dh(&(cert->dh_tmp_b), dh)) {
                return (0);
            }
            if (cert->dh_tmp == NULL) {
                if (!ssl3_set_tmp_dh(&(cert->dh_tmp), dh)) {
                    return (0);
                }
            }
        } else {
            if (!ssl3_set_tmp_dh(&(cert->dh_tmp), dh)) {
                return (0);
            }
        }
        return (1);
    }
    case SSL_CTRL_SET_TMP_DH_CB:
        cert->dh_tmp_cb = (DH * (*)()) parg;
        break;
    case SSL_CTRL_CTX_EXTRA_CHAIN_CERT:
        if (ctx->extra_certs == NULL) {
            if ((ctx->extra_certs = sk_new(NULL)) == NULL) {
                return (0);
            }
        }
        sk_push(ctx->extra_certs, (char *)parg);
        break;
    default:
        return (0);
    }
    return (1);
}
