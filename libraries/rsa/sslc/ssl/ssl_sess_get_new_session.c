// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > ssl_sess_get_new_session.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (ssl_sess.c).
   ssl_get_new_session: gives the connection a fresh session, with a random identifier not yet in the cache when one
   is asked for. */
/* ssl/ssl_sess.c */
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
#include "nethttp/sslc-2.1.0/crypto/lhash/lhash.h"
#include "ssl/crypto/rand/rand_2.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#include "rcom/r_rand.h"

#ifndef NOPROTO
void SSL_SESSION_list_remove(SSL_CTX *ctx, SSL_SESSION *s);
void SSL_SESSION_list_add(SSL_CTX *ctx,SSL_SESSION *s);
int ssl_session_remove_locked(SSL_CTX *ctx, SSL_SESSION *c);
#else
void SSL_SESSION_list_remove();
void SSL_SESSION_list_add();
int ssl_session_remove_locked();
#endif

extern char D_0071F558[];
/* match: the original's __FILE__ string stays in the game's data. */
#undef __FILE__
#define __FILE__ D_0071F558
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_sess.c ssl_get_new_session
#line 86
int ssl_get_new_session(s, session)
SSL *s;
int session; {
    SSL_SESSION *ss=NULL;

    if ((ss=SSL_SESSION_new()) == NULL) return(0);

    /* If the context has a default timeout, use it */
    if (s->ctx->session_timeout == 0)
        ss->timeout=SSL_get_default_timeout(s);
    else
        ss->timeout=s->ctx->session_timeout;

    if (s->session != NULL)
        {
        SSL_SESSION_free(s->session);
        s->session=NULL;
        }

    if (session)
        {
        if (s->version == SSL2_CLIENT_VERSION)
            {
            ss->ssl_version=SSL2_VERSION;
            ss->session_id_length=SSL2_SSL_SESSION_ID_LENGTH;
            }
        else if (s->version == SSL3_VERSION)
            {
            ss->ssl_version=SSL3_VERSION;
            ss->session_id_length=SSL3_SSL_SESSION_ID_LENGTH;
            }
        else if (s->version == TLS1_VERSION)
            {
            ss->ssl_version=TLS1_VERSION;
            ss->session_id_length=SSL3_SSL_SESSION_ID_LENGTH;
            }
        else
            {
            SSLerr(181,259);
            SSL_SESSION_free(ss);
            return(0);
            }

        for (;;)
            {
            SSL_SESSION *r;

            R_rand_bytes(R_rand_get_default(),ss->session_id,
                ss->session_id_length);
            CRYPTO_r_lock(CRYPTO_LOCK_SSL_CTX);
            r=(SSL_SESSION *)lh_retrieve(s->ctx->sessions,
                (char *)ss);
            CRYPTO_r_unlock(CRYPTO_LOCK_SSL_CTX);
            if (r == NULL) break;
            /* else - woops a session_id match */
            }
        }
    else
        {
        ss->session_id_length=0;
        }

    memcpy(ss->sid_ctx,s->sid_ctx,s->sid_ctx_length);
    ss->sid_ctx_length=s->sid_ctx_length;
    s->session=ss;
    ss->ssl_version=s->version;

    return(1);
    }

#line 157 /* the line number is part of the binary */

int ssl_session_remove_locked();

#undef SSL_CTX_get_timeout
#undef SSL_CTX_set_timeout

long SSL_CTX_set_timeout();

long SSL_CTX_get_timeout();

typedef struct timeout_param_st
    {
    SSL_CTX *ctx;
    void *rtime;
    LHASH *cache;
    } TIMEOUT_PARAM;

void timeout();

void SSL_SESSION_list_remove();

void SSL_SESSION_list_add();
