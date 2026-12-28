// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > ssl > ssl_sess_session_new.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (ssl_sess.c).
   SSL_SESSION_new, removal from the cache, SSL_set_session and SSL_CTX_flush_sessions. */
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

/* the donor headers' and sources' names for these */

#define ssl_session_meth D_0071994C
#include <stdio.h>
#include "nethttp/sslc-2.1.0/crypto/lhash/lhash.h"
#include "ssl/crypto/rand/rand_2.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#include "rcom/r_rand.h"

#ifndef NOPROTO
void SSL_SESSION_list_remove(SSL_CTX *ctx, SSL_SESSION *s);
void SSL_SESSION_list_add(SSL_CTX *ctx,SSL_SESSION *s);
int ssl_ctx_remove_session_nolock(SSL_CTX *ctx, SSL_SESSION *c);
#else
void SSL_SESSION_list_remove();
void SSL_SESSION_list_add();
int ssl_ctx_remove_session_nolock();
#endif

extern STACK *ssl_session_meth;

// src: OPENBN ref/sslc-2.1.0/ssl/ssl_sess.c SSL_SESSION_new
#line 113

char D_0071F570[32] = "99991231235959.9Z";

char D_0071F540[48] =
    "(NONE)\0\0"
    "TLSv1/SSLv3\0\0\0\0\0"
    "./ssl/../ssl/ssl_sess.c";

SSL_SESSION *SSL_SESSION_new() {
    SSL_SESSION *ss;

    ss=(SSL_SESSION *)R_malloc(sizeof(SSL_SESSION));
    if (ss == NULL)
        {
#line 71 /* the line number is part of the binary */
        SSLerr(SSL_F_SSL_SESSION_NEW,ERR_R_MALLOC_FAILURE);
        return(0);
        }
    memset(ss,0,sizeof(SSL_SESSION));

    ss->references=1;
    ss->timeout=60*5+4; /* 5 minute timeout by default */
    ss->rtime=R_time_new();
    ss->prev=NULL;
    ss->next=NULL;
    CRYPTO_new_ex_data(ssl_session_meth,(char *)ss,&ss->ex_data);
    return(ss);
    }

#line 157 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/ssl_sess.c ssl_session_remove_locked
int ssl_ctx_remove_session_nolock(ctx,c)
SSL_CTX *ctx;
SSL_SESSION *c; {
    SSL_SESSION *r;
    int ret=0;

    r=(SSL_SESSION *)lh_delete(ctx->sessions,(char *)c);
    if (r != NULL)
        {
        ret=1;
        SSL_SESSION_list_remove(ctx,c);
        }
    if (ret)
        {
        r->not_resumable=1;
        if (ctx->remove_session_cb != NULL)
            ctx->remove_session_cb(ctx,r);
        SSL_SESSION_free(r);
        }
    return(ret);
    }

extern char D_0071F558[];
/* match: the original's __FILE__ string stays in the game's data. */
#undef __FILE__
#define __FILE__ D_0071F558
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_sess.c SSL_set_session
#line 460
int SSL_set_session(s, session)
SSL *s;
SSL_SESSION *session; {
    int ret=0;
    SSL_METHOD *meth;

    if (session != NULL)
        {
        meth=s->ctx->method->get_ssl_method(session->ssl_version);
        if (meth == NULL)
            meth=s->method->get_ssl_method(session->ssl_version);
        if (meth == NULL)
            {
#line 416 /* the line number is part of the binary */
            SSLerr(196,240);
            goto err;
            }

        if (meth != s->method)
            {
            if (!SSL_set_ssl_method(s,meth))
                goto err;
            if (!s->ctx->session_timeout)
                session->timeout=SSL_get_default_timeout(s);
            else
                session->timeout=s->ctx->session_timeout;
            }

        CRYPTO_add(&session->references,1,CRYPTO_LOCK_SSL_SESSION);
        if (s->session != NULL)
            SSL_SESSION_free(s->session);
        s->session=session;
        ret=1;
        }
    else
        {
        if (s->session != NULL)
            {
            SSL_SESSION_free(s->session);
            s->session=NULL;
            }
        meth=s->ctx->method;
        if (meth != s->method)
            {
            if (!SSL_set_ssl_method(s,meth))
                goto err;
            }
        ret=1;
        }
err:
    return(ret);
    }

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

extern char D_0071F558[];
extern char D_0071F570[];
/* match: the original's __FILE__ string stays in the game's data. */
#undef __FILE__
#define __FILE__ D_0071F558
/* @bug: a context without a session cache returns before tp.rtime is freed. */
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_sess.c SSL_CTX_flush_sessions
void SSL_CTX_flush_sessions(s,t)
SSL_CTX *s;
long t; {
    unsigned long i;
    TIMEOUT_PARAM tp;

    tp.ctx=s;
    tp.rtime=R_time_new();
    tp.cache=SSL_CTX_sessions(s);
    if (tp.cache == NULL) return;
    if (t == 0)
        R_time_import(D_0071F570 /* "99991231235959.9Z" */,17,2,tp.rtime);
    else
        R_time(tp.rtime);
#line 565 /* the line number is part of the binary */
    CRYPTO_w_lock(CRYPTO_LOCK_SSL_CTX);
    i=tp.cache->down_load;
    tp.cache->down_load=0;
    lh_doall_arg(tp.cache,(void (*)())timeout,(char *)&tp);
    tp.cache->down_load=i;
    CRYPTO_w_unlock(CRYPTO_LOCK_SSL_CTX);
    R_time_free(tp.rtime);
    }

void SSL_SESSION_list_remove();

void SSL_SESSION_list_add();
