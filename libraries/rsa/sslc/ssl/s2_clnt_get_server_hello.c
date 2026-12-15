// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > s2_clnt_get_server_hello.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s2_clnt.c).
   get_server_hello of the SSL 2 client: reads SERVER-HELLO, checks a resumed session, or takes the server's
   certificate and picks a shared cipher. */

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

int get_server_hello(SSL *s);

#else

int get_server_hello();

#endif

#define n2sp(c, s)   ((s)=(((unsigned int)((c)[0]))<< 8)| \
                 ((unsigned int)((c)[1])), (c)+=2)

// src: OPENBN ref/sslc-2.1.0/ssl/s2_clnt.c get_server_hello
#line 256

int get_server_hello(s)
SSL *s;
{
    unsigned int len;
    unsigned char *buf;
    unsigned char *p;
    int i, j;
    STACK *sk = NULL, *cl;
    void (*acb)() = NULL;
    void *acbarg = NULL;

    if (s->alert_info_cb != NULL) {
        acb = s->alert_info_cb;
        acbarg = s->alert_info_cb_arg;
    } else if (s->ctx->ctx_alert_info_cb != NULL) {
        acb = s->ctx->ctx_alert_info_cb;
        acbarg = s->ctx->ctx_alert_info_cb_arg;
    }

    buf = (unsigned char *)s->init_buf->data;
    p = buf;
    if (s->state == SSL2_ST_GET_SERVER_HELLO_A) {
        i = ssl2_read(s, (char *)&(buf[s->init_num]), 11 - s->init_num);
        if (i < (11 - s->init_num)) {
            return (ssl2_part_read(s, SSL_F_GET_SERVER_HELLO, i));
        }

        if (*(p++) != SSL2_MT_SERVER_HELLO) {
            if (p[-1] != SSL2_MT_ERROR) {
                ssl2_return_error(s, SSL2_PE_UNDEFINED_ERROR);
#line 289 /* the line number is part of the binary */
                SSLerr(SSL_F_GET_SERVER_HELLO, 212);
            } else
#line 293 /* the line number is part of the binary */
                SSLerr(SSL_F_GET_SERVER_HELLO, 200);
            return (-1);
        }
        s->hit = (*(p++)) ? 1 : 0;
        s->s2->tmp.cert_type = *(p++);
        n2sp(p, i);
        if (i < s->version) {
            s->version = i;
        }
        n2sp(p, len);
        s->s2->tmp.cert_length = len;
        n2sp(p, len);
        s->s2->tmp.csl = len;
        n2sp(p, len);
        if (len > SSL2_MAX_CONNECTION_ID_LENGTH) {
            SSLerr(SSL_F_GET_SERVER_HELLO, 1110);
            return (-1);
        }
        s->s2->tmp.conn_id_length = len;
        s->state = SSL2_ST_GET_SERVER_HELLO_B;
        s->init_num = 0;
    }

    /* SSL2_ST_GET_SERVER_HELLO_B */
    j = s->s2->tmp.cert_length + s->s2->tmp.csl + s->s2->tmp.conn_id_length - s->init_num;
    /* SSL-C: the buffer grows to the size of the message */
    if (!BUF_MEM_grow(s->init_buf, j + s->init_num)) {
        return (-1);
    }
    buf = (unsigned char *)s->init_buf->data;
    i = ssl2_read(s, (char *)&(buf[s->init_num]), j);
    if (i != j) {
        return (ssl2_part_read(s, SSL_F_GET_SERVER_HELLO, i));
    }

    /* things are looking good */

    p = buf;
    if (s->hit) {
        if (s->s2->tmp.cert_length != 0) {
            if (acb != NULL) {
                acb(s, SSL_CB_READ_ALERT, 0, acbarg);
            }
#line 325 /* the line number is part of the binary */
            SSLerr(SSL_F_GET_SERVER_HELLO, 216);
            return (-1);
        }
        if (s->s2->tmp.cert_type != 0) {
            if (!(s->options & SSL_OP_SSLREF2_REUSE_CERT_TYPE_BUG)) {
                if (acb != NULL) {
                    acb(s, SSL_CB_READ_ALERT, 0, acbarg);
                }
                SSLerr(SSL_F_GET_SERVER_HELLO, 217);
                return (-1);
            }
        }
        if (s->s2->tmp.csl != 0) {
            if (acb != NULL) {
                acb(s, SSL_CB_READ_ALERT, 0, acbarg);
            }
            SSLerr(SSL_F_GET_SERVER_HELLO, 218);
            return (-1);
        }
    } else {
        /* we need to do this incase we were trying to reuse a
         * client session but others are already reusing it.
         * If this was a new 'blank' session ID, the session-id
         * length will still be 0 */
        if (s->session->session_id_length > 0) {
            if (!ssl_get_new_session(s, 0)) {
                ssl2_return_error(s, SSL2_PE_UNDEFINED_ERROR);
                return (-1);
            }
        }

        if (ssl2_set_certificate(s, s->s2->tmp.cert_type, s->s2->tmp.cert_length, p) <= 0) {
            ssl2_return_error(s, SSL2_PE_BAD_CERTIFICATE);
            return (-1);
        }
        p += s->s2->tmp.cert_length;

        if (s->s2->tmp.csl == 0) {
            ssl2_return_error(s, SSL2_PE_NO_CIPHER);
#line 381 /* the line number is part of the binary */
            SSLerr(SSL_F_GET_SERVER_HELLO, 184);
            return (-1);
        }

        /* load the ciphers */
        sk = ssl_bytes_to_cipher_list(s, p, s->s2->tmp.csl, &s->session->ciphers);
        p += s->s2->tmp.csl;
        if (sk == NULL) {
            ssl2_return_error(s, SSL2_PE_UNDEFINED_ERROR);
#line 396 /* the line number is part of the binary */
            SSLerr(SSL_F_GET_SERVER_HELLO, ERR_R_MALLOC_FAILURE);
            return (-1);
        }

        sk_set_cmp_func(sk, ssl_cipher_ptr_id_cmp);

        /* get the array of ciphers we will accept */
        cl = ssl_get_ciphers_by_id(s);

        for (i = 0; i < sk_num(cl); i++) {
            if (sk_find(sk, sk_value(cl, i)) >= 0) {
                break;
            }
        }

        if (i >= sk_num(cl)) {
            ssl2_return_error(s, SSL2_PE_NO_CIPHER);
#line 419 /* the line number is part of the binary */
            SSLerr(SSL_F_GET_SERVER_HELLO, 185);
            return (-1);
        }
        s->session->cipher = (SSL_CIPHER *)sk_value(cl, i);

        /* SSL-C: the peer certificate goes through the fork's SSLCERT_* */
        if (s->session->peer != NULL) {
            SSLCERT_free(s->session->peer);
        }
        SSLCERT_reference_inc(s->session->cert->key->x509);
        s->session->peer = s->session->cert->key->x509;
    }

    s->s2->conn_id_length = s->s2->tmp.conn_id_length;
    memcpy(s->s2->conn_id, p, s->s2->tmp.conn_id_length);
    return (1);
}

#line 799 /* the line number is part of the binary */
#line 1016 /* the line number is part of the binary */
