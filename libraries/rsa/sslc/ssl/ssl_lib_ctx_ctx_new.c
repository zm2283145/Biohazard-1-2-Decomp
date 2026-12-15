// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > ssl_lib_ctx_ctx_new.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (ssl_lib_ctx.c).
   SSL_CTX_new: creates a context with its certificate set, session cache, certificate store, cipher list and
   digests. */

/* ssl/ssl_lib.c */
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
#include "nethttp/sslc-2.1.0/crypto/lhash/lhash.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"

extern struct SslCtxGlobal {
    STACK *ssl_meth;
    STACK *unk04;
    STACK *ssl_ctx_meth;
};

struct SslCtxGlobal *get_sslc_global(void);

// src: OPENBN ref/sslc-2.1.0/ssl/ssl_lib_ctx.c SSL_CTX_new
#line 78

SSL_CTX *SSL_CTX_new(meth)
SSL_METHOD *meth;
{
    SSL_CTX *ret = NULL;
    STACK *ex_meth = get_sslc_global()->ssl_ctx_meth;

    if (meth == NULL) {
#line 1276 /* the line number is part of the binary */
        SSLerr(168, 196);
        return (NULL);
    }
    ret = (SSL_CTX *)Malloc(sizeof(SSL_CTX));
    if (ret == NULL) {
        goto err;
    }

    memset(ret, 0, sizeof(SSL_CTX));

    ret->method = meth;

    ret->cert_store = NULL;
    ret->session_cache_mode = SSL_SESS_CACHE_SERVER;
    ret->session_cache_size = SSL_SESSION_CACHE_MAX_SIZE_DEFAULT;
    ret->session_cache_head = NULL;
    ret->session_cache_tail = NULL;

    /* We take the system default */
    ret->session_timeout = meth->get_timeout();

    ret->new_session_cb = NULL;
    ret->remove_session_cb = NULL;
    ret->get_session_cb = NULL;

    memset(&ret->sess_connect, 0, 44);

    ret->references = 1;
    ret->info_callback = NULL;
    ret->ctx_alert_info_cb = NULL;
    ret->ctx_alert_info_cb_arg = NULL;
    ret->ctx_app_data_cb = NULL;
    ret->ctx_app_data_cb_arg = NULL;
    ret->verify_cb = 0;
    ret->verify_cb_arg = 0;

    ret->app_verify_callback = NULL;
    ret->app_verify_arg = NULL;

    ret->default_read_ahead = 0;
    ret->default_verify_mode = SSL_VERIFY_NONE;
    ret->default_verify_depth = -1;
    ret->default_verify_callback = NULL;
    if ((ret->default_cert = ssl_cert_new()) == NULL) {
        goto err;
    }

    ret->default_passwd_callback = NULL;
    ret->client_cert_cb = NULL;

    ret->sessions = lh_new(SSL_SESSION_hash, SSL_SESSION_cmp);
    if (ret->sessions == NULL) {
        goto err;
    }
    ret->cert_store = SSLCERT_STORE_new();
    if ((ret->cert_store != NULL) && (SSL_get_ex_data_X509_STORE_CTX_idx() < 0)) {
#line 1357 /* the line number is part of the binary */
        SSLerr(168, 269);
        goto err;
    }

    ssl_create_cipher_list(ret->method, &ret->cipher_list, &ret->cipher_list_by_id, SSL_DEFAULT_CIPHER_LIST);
    if ((ret->cipher_list == NULL) || (sk_num(ret->cipher_list) <= 0)) {
#line 1369 /* the line number is part of the binary */
        SSLerr(168, 161);
        goto err2;
    }

    if ((ret->rsa_md5 = EVP_OBJ_get_digestbyname("ssl2-md5")) == NULL) {
        SSLerr(168, 241);
        goto err2;
    }
    if ((ret->md5 = EVP_OBJ_get_digestbyname("ssl3-md5")) == NULL) {
        SSLerr(168, 242);
        goto err2;
    }
    if ((ret->sha1 = EVP_OBJ_get_digestbyname("ssl3-sha1")) == NULL) {
        SSLerr(168, 243);
        goto err2;
    }
    if (SSL_feature_test(2)) {
        if ((ret->dss1 = EVP_OBJ_get_digestbyname("DSA-SHA1")) == NULL) {
#line 1393 /* the line number is part of the binary */
            SSLerr(168, 1102);
            goto err2;
        }
    } else {
        ret->dss1 = NULL;
    }

    if ((ret->client_CA = sk_new_null()) == NULL) {
        goto err;
    }

    CRYPTO_new_ex_data(ex_meth, (char *)ret, &ret->ex_data);

    ret->extra_certs = NULL;
    ret->default_rbuf_size = 4096;
    ret->default_wbuf_size = 16384;

    return (ret);
err:
#line 1430 /* the line number is part of the binary */
    SSLerr(168, 33);
err2:
    if (ret != NULL) {
        SSL_CTX_free(ret);
    }
    return (NULL);
}
