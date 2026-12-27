// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > ssl > s3_pkt_read_bytes.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_pkt.c).
   ssl3_read_bytes: returns bytes of the wanted record type, handling alerts, change cipher spec, hello requests and
   renegotiation on the way. */

/* ssl/s3_pkt.c */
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
#include <errno.h>
#include "nethttp/sslc-2.1.0/crypto/evp/evp.h"
#include "ssl/crypto/buffer/buffer.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#ifndef NOPROTO

int do_change_cipher_spec(SSL *ssl);

#else

int do_change_cipher_spec();

#endif
#line 689 /* the line number is part of the binary */

extern char D_0071E148[];


// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c ssl3_read_bytes
#line 733

#ifdef VERSION_F2
char D_0071E150[] = "SSL alert number ";
#else
char D_0071E150[24] = "SSL alert number ";
#endif

/* @bug: on renegotiation the new state is chosen by new_session OR SSL_ST_BEFORE, which is never zero, so it is
   always SSL_ST_ACCEPT, even on a client. SSLeay has the same precedence slip. */
int ssl3_read_bytes(s, type, buf, len)
SSL *s;
int type;
char *buf;
int len;
{
    int al, i, j, n, ret;
    SSL3_RECORD *rr;
    void (*cb)() = NULL, (*acb)() = NULL, (*hcb)() = NULL;
    void *acbarg = NULL, *cbarg = NULL;
    BIO *bio;
    int state;

    if (s->s3->rbuf.buf == NULL) { /* Not initalised yet */
        if (!ssl3_setup_buffers(s)) {
            return (-1);
        }
    }

    if (!s->in_handshake) {
        if (SSL_state(s) & SSL_ST_INIT) {
            if (s->handshake_func == NULL) {
#line 757 /* the line number is part of the binary */
                SSLerr(149, 1101);
                return (-1);
            }
            i = s->handshake_func(s);
            if (i < 0) {
                return (i);
            }
            if (i == 0) {
                SSLerr(149, 229);
                return (-1);
            }
        }
    }
start:
    s->rwstate = SSL_NOTHING;

    /* s->s3->rrec.type - is the type of record
     * s->s3->rrec.data,    - data
     * s->s3->rrec.off, 	- ofset into 'data' for next read
     * s->s3->rrec.length,  - number of bytes. */
    rr = &(s->s3->rrec);

    /* get new packet */
    if ((rr->length == 0) || (s->rstate == SSL_ST_READ_BODY)) {
        ret = ssl3_get_record(s);
        if (ret <= 0) {
            return (ret);
        }
    }

    /* we now have a packet which can be read and processed */

    if ((s->s3->change_cipher_spec && (rr->type != SSL3_RT_HANDSHAKE)) ||
        ((s->s3->flags & 0x800000L) && (rr->type != SSL3_RT_CHANGE_CIPHER_SPEC))) {
        al = SSL_AD_UNEXPECTED_MESSAGE;
        SSLerr(149, 145);
        goto err;
    }

    /* If the other end has shutdown, throw anything we read away */
    if (s->shutdown & SSL_RECEIVED_SHUTDOWN) {
        rr->length = 0;
        s->rwstate = SSL_NOTHING;
        return (0);
    }

    /* Check for an incoming 'Client Request' message */
    if ((rr->type == SSL3_RT_HANDSHAKE) && (rr->length == 4) && (rr->data[0] == SSL3_MT_CLIENT_REQUEST) &&
        (s->session != NULL) && (s->session->cipher != NULL)) {
        if ((rr->data[1] != 0) || (rr->data[2] != 0) || (rr->data[3] != 0)) {
            al = SSL_AD_DECODE_ERROR;
            SSLerr(149, 105);
            goto err;
        }

        if (s->info_callback != NULL) {
            hcb = s->info_callback;
        } else if (s->ctx->info_callback != NULL) {
            hcb = s->ctx->info_callback;
        }

        if (hcb != NULL) {
            state = s->state;
            s->state = 4353;
            hcb(s, SSL_CB_CONNECT_LOOP, 1);
            s->state = state;
        }

        if (SSL_is_init_finished(s) && !(s->s3->flags & SSL3_FLAGS_NO_RENEGOTIATE_CIPHERS) && !s->s3->renegotiate) {
            ssl3_renegotiate(s);
            if (ssl3_renegotiate_check(s)) {
                n = s->handshake_func(s);
                if (n < 0) {
                    return (n);
                }
                if (n == 0) {
                    SSLerr(149, 229);
                    return (-1);
                }
            }
        }
        rr->length = 0;
        /* ZZZ */ goto start;
    }

    /* if it is not the type we want, or we have shutdown and want
     * the peer shutdown */
    if ((rr->type != type) || (s->shutdown & SSL_SENT_SHUTDOWN)) {
        if (rr->type == SSL3_RT_ALERT) {
            if ((rr->length != 2) || (rr->off != 0)) {
                al = SSL_AD_DECODE_ERROR;
                SSLerr(149, 101);
                goto f_err;
            }

            i = rr->data[0];
            n = rr->data[1];

            /* clear from buffer */
            rr->length = 0;

            if (s->info_callback != NULL) {
                cb = s->info_callback;
            } else if (s->ctx->info_callback != NULL) {
                cb = s->ctx->info_callback;
            }

            if (s->alert_info_cb != NULL) {
                acb = s->alert_info_cb;
                acbarg = s->alert_info_cb_arg;
            } else if (s->ctx->ctx_alert_info_cb != NULL) {
                acb = s->ctx->ctx_alert_info_cb;
                acbarg = s->ctx->ctx_alert_info_cb_arg;
            }

            if (cb != NULL) {
                j = (i << 8) | n;
                cb(s, SSL_CB_READ_ALERT, j);
            }
            if (acb != NULL) {
                j = (i << 8) | n;
                acb(s, SSL_CB_READ_ALERT, j, acbarg);
            }

            if (i == 1) {
                s->s3->warn_alert = n;
                if (n == SSL_AD_CLOSE_NOTIFY) {
                    s->shutdown |= SSL_RECEIVED_SHUTDOWN;
                    return (0);
                }
            } else if (i == 2) {
                char tmp[16];

                s->rwstate = SSL_NOTHING;
                s->s3->fatal_alert = n;

                SSLerr(149, 1000 + n);
                sprintf(tmp, D_0071E148 /* "%d" */, n);
                ERR_add_error_data(2, D_0071E150 /* "SSL alert number " */, tmp);
                s->shutdown |= SSL_RECEIVED_SHUTDOWN;
                SSL_CTX_remove_session(s->ctx, s->session);
                return (0);
            } else {
                al = SSL_AD_ILLEGAL_PARAMETER;
                SSLerr(149, 246);
                goto f_err;
            }

            rr->length = 0;
            goto start;
        }

        if (s->shutdown & SSL_SENT_SHUTDOWN) {
            s->rwstate = SSL_NOTHING;
            rr->length = 0;
            return (0);
        }

        if (rr->type == SSL3_RT_CHANGE_CIPHER_SPEC) {
            if ((rr->length != 1) || (rr->off != 0) || (rr->data[0] != SSL3_MT_CCS)) {
                i = SSL_AD_ILLEGAL_PARAMETER;
                SSLerr(149, 103);
                goto err;
            }

            rr->length = 0;
            s->s3->change_cipher_spec = 1;
            if (!do_change_cipher_spec(s)) {
                goto err;
            } else {
                goto start;
            }
        }

        /* else we have a handshake */
        if ((rr->type == SSL3_RT_HANDSHAKE) && !s->in_handshake) {
            if (((s->state & SSL_ST_MASK) == SSL_ST_OK) && !(s->s3->flags & 0x1)) {
                if (s->s3->flags & 0x10) {
                    s->state = 4560;
                    s->s3->flags &= ~0x10;
                } else {
                    s->state = (s->new_session | SSL_ST_BEFORE) ? SSL_ST_ACCEPT : SSL_ST_CONNECT;
                    s->quiet_shutdown = 1;
                }
            }
            n = s->handshake_func(s);
            if (n < 0) {
                return (n);
            }
            if (n == 0) {
                SSLerr(149, 229);
                return (-1);
            }

            /* In the case where we try to read application data
             * the first time, but we trigger an SSL handshake, we
             * return -1 with the retry option set.  I do this
             * otherwise renegotiation can cause nasty problems
             * in the non-blocking world */

            s->rwstate = SSL_READING;
            bio = SSL_get_rbio(s);
            BIO_clear_retry_flags(bio);
            BIO_set_retry_read(bio);
            return (-1);
        }

        switch (rr->type) {
        default:
#ifndef NO_TLS
            /* TLS just ignores unknown message types */
            if (s->version == TLS1_VERSION) {
                goto start;
            }
#endif
        case SSL3_RT_CHANGE_CIPHER_SPEC:
        case SSL3_RT_ALERT:
        case SSL3_RT_HANDSHAKE:
            al = SSL_AD_UNEXPECTED_MESSAGE;
            SSLerr(149, 245);
            goto f_err;
        case SSL3_RT_APPLICATION_DATA:
            /* At this point, we were expecting something else,
             * but have application data.  What we do is set the
             * error, and return -1.  On the way out, if the
             * library was running inside ssl3_read() and it makes
             * sense to read application data at this point, we
             * will indulge it.  This will mostly happen during
             * session renegotiation.
             */
            /* match: Outbreak's version tests the flag for non-zero and clears it. */
            if (s->s3->in_read_app_data && (s->s3->total_renegotiations != 0) &&
                (((s->state & SSL_ST_CONNECT) && (s->state >= SSL3_ST_CW_CLNT_HELLO_A) &&
                  (s->state <= SSL3_ST_CR_SRVR_HELLO_A)) ||
                 ((s->state & SSL_ST_ACCEPT) && (s->state <= SSL3_ST_SW_HELLO_REQ_A) &&
                  (s->state >= SSL3_ST_SR_CLNT_HELLO_A)))) {
                s->s3->in_read_app_data = 0;
                return (-1);
            } else {
                al = SSL_AD_UNEXPECTED_MESSAGE;

                SSLerr(149, 245);
                goto f_err;
            }
        }
    }

    /* make sure that we are not getting application data when we
     * are doing a handshake for the first time */
    if (SSL_in_init(s) && (type == SSL3_RT_APPLICATION_DATA) && (s->enc_read_ctx == NULL)) {
        al = SSL_AD_UNEXPECTED_MESSAGE;
        SSLerr(149, 100);
        goto f_err;
    }

    if (!s->in_handshake) {
        if (s->app_data_cb != NULL) {
            cb = s->app_data_cb;
            cbarg = s->app_data_cb_arg;
        } else if (s->ctx->ctx_app_data_cb != NULL) {
            cb = s->ctx->ctx_app_data_cb;
            cbarg = s->ctx->ctx_app_data_cb_arg;
        }
        if (cb != NULL) {
            cb(s, 4, cbarg);
        }
    }

    if (len <= 0) {
        return (len);
    }

    if ((unsigned int)len > rr->length) {
        n = rr->length;
    } else {
        n = len;
    }

    memcpy(buf, &(rr->data[rr->off]), (unsigned int)n);
    rr->length -= n;
    rr->off += n;
    if (rr->length <= 0) {
        s->rstate = SSL_ST_READ_HEADER;
        rr->off = 0;
    }

    if (type == SSL3_RT_HANDSHAKE) {
        ssl3_finish_mac(s, (unsigned char *)buf, n);
    }
    return (n);
f_err:
    ssl3_send_alert(s, SSL3_AL_FATAL, al);
err:
    return (-1);
}

int do_change_cipher_spec();
