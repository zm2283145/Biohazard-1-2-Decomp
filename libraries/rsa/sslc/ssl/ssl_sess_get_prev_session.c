// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > ssl_sess_get_prev_session.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (ssl_sess.c).
   ssl_get_prev_session: finds the session a peer wants to resume, in the cache or through the application, and
   rejects an expired one. */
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

#line 157 /* the line number is part of the binary */

extern char D_0071F558[];
/* match: the original's __FILE__ string stays in the game's data. */
#undef __FILE__
#define __FILE__ D_0071F558
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_sess.c ssl_get_prev_session
#line 157
int ssl_get_prev_session(s,session_id,len)
SSL *s;
unsigned char *session_id;
int len;
{
    SSL_SESSION *ret=NULL,data;
    int rc;

    /* conn_init();*/
    data.ssl_version=s->version;
    data.session_id_length=len;
    if ((unsigned int)len > SSL_MAX_SSL_SESSION_ID_LENGTH)
        return(0);
    memcpy(data.session_id,session_id,len);

    if (!(s->ctx->session_cache_mode & SSL_SESS_CACHE_NO_INTERNAL_LOOKUP))
        {
        CRYPTO_r_lock(CRYPTO_LOCK_SSL_CTX);
        ret=(SSL_SESSION *)lh_retrieve(s->ctx->sessions,(char *)&data);
        CRYPTO_r_unlock(CRYPTO_LOCK_SSL_CTX);
        }

    if (ret == NULL)
        {
        int copy=1;

        s->ctx->sess_miss++;
        ret=NULL;
        if ((s->ctx->get_session_cb != NULL) &&
            ((ret=s->ctx->get_session_cb(s,session_id,len,&copy))
                != NULL))
            {
            s->ctx->sess_cb_hit++;

            /* The following should not return 1, otherwise,
             * things are very strange */
            SSL_CTX_add_session(s->ctx,ret);
            /* auto free it */
            if (!copy)
                SSL_SESSION_free(ret);
            }
        if (ret == NULL) return(0);
        }

    if (s->sid_ctx_length != 0)
        {
        if (s->sid_ctx_length != ret->sid_ctx_length) goto err;
        if (memcmp(s->sid_ctx,ret->sid_ctx,s->sid_ctx_length) != 0) goto err;
        }

    if (ret->cipher == NULL)
        {
        char buf[5],*p;
        unsigned long l;

        p=buf;
        l=ret->cipher_id;
        l2n(l,p);
        if ((ret->ssl_version>>8) == SSL3_VERSION_MAJOR)
            ret->cipher=ssl_get_cipher_by_char(s,&(buf[2]));
        else
            ret->cipher=ssl_get_cipher_by_char(s,&(buf[1]));
        if (ret->cipher == NULL)
            return(0);
        }























    CRYPTO_add(&ret->references,1,CRYPTO_LOCK_SSL_SESSION);

        {
        void *now,*exp;

        now=R_time_new();
        exp=R_time_new();
        R_time_offset(exp,ret->rtime,(int)ret->timeout,0);
        rc=R_time_cmp(exp,R_time(now));
        R_time_free(exp);
        R_time_free(now);
        if (rc == -1)
            {
            s->ctx->sess_timeout++;
            /* remove it from the cache */
            SSL_CTX_remove_session(s->ctx,ret);
            SSL_SESSION_free(ret);  /* again to actually Free it */
            return(0);
            }
        }

    s->ctx->sess_hit++;

    /* again, just leave the session
     * if it is the same session, we have just incremented and
     * then decremented the reference count :-) */
    if (s->session != NULL)
        SSL_SESSION_free(s->session);
    s->session=ret;
    return(1);
err:
    return(0);
    }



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
