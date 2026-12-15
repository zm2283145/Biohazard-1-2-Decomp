// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > s3_clnt_connect.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_clnt.c).
   The SSL 3 and TLS client handshake: ssl3_connect's state machine, CLIENT-HELLO, SERVER-HELLO and
   CERTIFICATE-VERIFY. */

/* ssl/s3_clnt.c */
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
#include "ssl/crypto/buffer/buffer.h"
#include "ssl/crypto/rand/rand_2.h"
#include "nethttp/sslc-2.1.0/crypto/objects/objects.h"
#include "nethttp/sslc-2.1.0/crypto/evp/evp.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#include "rcom/r_rand.h"
#ifndef NOPROTO

int ssl3_client_hello(SSL *s);

int ssl3_get_server_hello(SSL *s);

int ssl3_get_certificate_request(SSL *s);

int ssl3_get_server_done(SSL *s);

int ssl3_send_client_verify(SSL *s);

int ssl3_send_client_certificate(SSL *s);

int ssl3_send_client_key_exchange(SSL *s);

int ssl3_get_key_exchange(SSL *s);

int ssl3_get_server_certificate(SSL *s);

int ssl3_check_cert_and_algorithm(SSL *s);

#else

int ssl3_client_hello();

int ssl3_get_server_hello();

int ssl3_get_certificate_request();

int ssl3_get_server_done();

int ssl3_send_client_verify();

int ssl3_send_client_certificate();

int ssl3_send_client_key_exchange();

int ssl3_get_key_exchange();

int ssl3_get_server_certificate();

int ssl3_check_cert_and_algorithm();

#endif

/* SSL-C: no time()/RAND_seed: the entropy goes to R_rand_add_entropy. */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_clnt.c ssl3_connect
#line 131

int ssl3_connect(s)
SSL *s;
{
    BUF_MEM *buf;
    long num1;
    unsigned long l;
    void (*cb)() = NULL;
    int ret = -1;
    int new_state, state, skip = 0;
    ;

    R_rand_add_entropy(R_rand_get_default(), 2);
    ERR_clear_error();
    clear_sys_error();

    if (s->info_callback != NULL) {
        cb = s->info_callback;
    } else if (s->ctx->info_callback != NULL) {
        cb = s->ctx->info_callback;
    }

    s->in_handshake++;

    for (;;) {
        state = s->state;

        switch (s->state) {
        case SSL_ST_RENEGOTIATE:
            s->quiet_shutdown = 1;
            s->state = SSL_ST_CONNECT;
            s->ctx->sess_connect_renegotiate++;
            /* break */
        case SSL_ST_BEFORE:
        case SSL_ST_CONNECT:
        case SSL_ST_BEFORE | SSL_ST_CONNECT:
        case SSL_ST_OK | SSL_ST_CONNECT:

            s->new_session = 0;

            if (cb != NULL) {
                cb(s, SSL_CB_HANDSHAKE_START, 1);
            }

            /* s->version=SSL3_VERSION; */
            s->type = SSL_ST_CONNECT;

            if (s->init_buf == NULL) {
                if ((buf = BUF_MEM_new()) == NULL) {
                    ret = -1;
                    goto end;
                }
                if (!BUF_MEM_grow(buf, 2048)) {
                    ret = -1;
                    goto end;
                }
                s->init_buf = buf;
            }

            if (!ssl3_setup_buffers(s)) {
                ret = -1;
                goto end;
            }

            /* setup buffing BIO */
            if (!ssl_init_wbio_buffer(s, 0)) {
                ret = -1;
                goto end;
            }

            /* don't push the buffering BIO quite yet */

            if (!ssl3_init_finished_mac(s)) {
                ret = -1;
                goto end;
            }

            s->state = SSL3_ST_CW_CLNT_HELLO_A;
            s->ctx->sess_connect++;
            s->init_num = 0;
            break;

        case SSL3_ST_CW_CLNT_HELLO_A:
        case SSL3_ST_CW_CLNT_HELLO_B:

            s->shutdown = 0;
            ret = ssl3_client_hello(s);
            if (ret <= 0) {
                goto end;
            }
            s->state = SSL3_ST_CR_SRVR_HELLO_A;
            s->init_num = 0;

            /* turn on buffering for the next lot of output */
            if (s->bbio != s->wbio) {
                s->wbio = BIO_push(s->bbio, s->wbio);
            }

            break;

        case SSL3_ST_CR_SRVR_HELLO_A:
        case SSL3_ST_CR_SRVR_HELLO_B:
            ret = ssl3_get_server_hello(s);
            if (ret <= 0) {
                goto end;
            }
            if (s->hit) {
                s->state = SSL3_ST_CR_FINISHED_A;
            } else {
                s->state = SSL3_ST_CR_CERT_A;
            }
            s->init_num = 0;
            break;

        case SSL3_ST_CR_CERT_A:
        case SSL3_ST_CR_CERT_B:
            /* Check if it is anon DH */
            if (!(s->s3->tmp.new_cipher->algorithms & SSL_aNULL)) {
                ret = ssl3_get_server_certificate(s);
                if (ret <= 0) {
                    goto end;
                }
            } else {
                skip = 1;
            }
            s->state = SSL3_ST_CR_KEY_EXCH_A;
            s->init_num = 0;
            break;

        case SSL3_ST_CR_KEY_EXCH_A:
        case SSL3_ST_CR_KEY_EXCH_B:
            ret = ssl3_get_key_exchange(s);
            if (ret <= 0) {
                goto end;
            }
            s->state = SSL3_ST_CR_CERT_REQ_A;
            s->init_num = 0;

            /* at this point we check that we have the
             * required stuff from the server */
            if (!ssl3_check_cert_and_algorithm(s)) {
                ret = -1;
                goto end;
            }
            break;

        case SSL3_ST_CR_CERT_REQ_A:
        case SSL3_ST_CR_CERT_REQ_B:
            ret = ssl3_get_certificate_request(s);
            if (ret <= 0) {
                goto end;
            }
            s->state = SSL3_ST_CR_SRVR_DONE_A;
            s->init_num = 0;
            break;

        case SSL3_ST_CR_SRVR_DONE_A:
        case SSL3_ST_CR_SRVR_DONE_B:
            ret = ssl3_get_server_done(s);
            if (ret <= 0) {
                goto end;
            }
            if (s->s3->tmp.cert_req) {
                s->state = SSL3_ST_CW_CERT_A;
            } else {
                s->state = SSL3_ST_CW_KEY_EXCH_A;
            }
            s->init_num = 0;

            break;

        case SSL3_ST_CW_CERT_A:
        case SSL3_ST_CW_CERT_B:
        case SSL3_ST_CW_CERT_C:
            ret = ssl3_send_client_certificate(s);
            if (ret <= 0) {
                goto end;
            }
            s->state = SSL3_ST_CW_KEY_EXCH_A;
            s->init_num = 0;
            break;

        case SSL3_ST_CW_KEY_EXCH_A:
        case SSL3_ST_CW_KEY_EXCH_B:
            ret = ssl3_send_client_key_exchange(s);
            if (ret <= 0) {
                goto end;
            }
            l = s->s3->tmp.new_cipher->algorithms;
            /* EAY EAY EAY need to check for DH fix cert
             * sent back */
            /* For TLS, cert_req is set to 2, so a cert chain
             * of nothing is sent, but no verify packet is sent */
            if (s->s3->tmp.cert_req == 1) {
                s->state = SSL3_ST_CW_CERT_VRFY_A;
            } else {
                s->state = SSL3_ST_CW_CHANGE_A;
                s->s3->change_cipher_spec = 0;
            }

            s->init_num = 0;
            break;

        case SSL3_ST_CW_CERT_VRFY_A:
        case SSL3_ST_CW_CERT_VRFY_B:
            ret = ssl3_send_client_verify(s);
            if (ret <= 0) {
                goto end;
            }
            s->state = SSL3_ST_CW_CHANGE_A;
            s->init_num = 0;
            s->s3->change_cipher_spec = 0;
            break;

        case SSL3_ST_CW_CHANGE_A:
        case SSL3_ST_CW_CHANGE_B:
            ret = ssl3_send_change_cipher_spec(s, SSL3_ST_CW_CHANGE_A, SSL3_ST_CW_CHANGE_B);
            if (ret <= 0) {
                goto end;
            }
            s->state = SSL3_ST_CW_FINISHED_A;
            s->init_num = 0;

            s->session->cipher = s->s3->tmp.new_cipher;
            if (!s->method->ssl3_enc->setup_key_block(s)) {
                ret = -1;
                goto end;
            }

            if (!s->method->ssl3_enc->change_cipher_state(s, SSL3_CHANGE_CIPHER_CLIENT_WRITE)) {
                ret = -1;
                goto end;
            }

            break;

        case SSL3_ST_CW_FINISHED_A:
        case SSL3_ST_CW_FINISHED_B:
            ret = ssl3_send_finished(s, SSL3_ST_CW_FINISHED_A, SSL3_ST_CW_FINISHED_B,
                                     s->method->ssl3_enc->client_finished, s->method->ssl3_enc->client_finished_len);
            if (ret <= 0) {
                goto end;
            }
            if (!s->debug) {
                s->state = SSL3_ST_CW_FLUSH;
            }

            /* clear flags */
            s->s3->flags &= ~SSL3_FLAGS_POP_BUFFER;
            if (s->hit) {
                if (!s->debug) {
                    s->s3->tmp.next_state = SSL_ST_OK;
                } else {
                    s->state = SSL_ST_OK;
                }
                if (s->options & 0x400000L) {
                    s->state = SSL_ST_OK;
                    s->s3->flags |= SSL3_FLAGS_POP_BUFFER;
                    s->s3->delay_buf_pop_ret = 0;
                }
            } else {
                if (!s->debug) {
                    s->s3->tmp.next_state = SSL3_ST_CR_FINISHED_A;
                } else {
                    s->state = SSL3_ST_CR_FINISHED_A;
                }
                if (s->options & 0x800000L) {
                    s->state = SSL_ST_OK;
                    s->s3->flags |= 0x14;
                    s->s3->delay_buf_pop_ret = 0;
                }
            }
            s->init_num = 0;
            break;

        case SSL3_ST_CR_FINISHED_A:
        case SSL3_ST_CR_FINISHED_B:

            ret = ssl3_get_finished(s, SSL3_ST_CR_FINISHED_A, SSL3_ST_CR_FINISHED_B);
            if (ret <= 0) {
                goto end;
            }

            if (s->hit) {
                s->state = SSL3_ST_CW_CHANGE_A;
            } else {
                s->state = SSL_ST_OK;
            }
            s->init_num = 0;
            break;

        case SSL3_ST_CW_FLUSH:
            /* number of bytes to be flushed */
            num1 = BIO_ctrl(s->wbio, BIO_CTRL_INFO, 0, NULL);
            if (num1 > 0) {
                s->rwstate = SSL_WRITING;
                num1 = BIO_flush(s->wbio);
                if (num1 <= 0) {
                    ret = -1;
                    goto end;
                }
                s->rwstate = SSL_NOTHING;
            }

            if (s->debug) {
                state = s->saved_state;
            }
            s->state = s->s3->tmp.next_state;
            break;

        case SSL_ST_OK:
            /* clean a few things up */
            if (!(s->s3->flags & 0x10)) {
                ssl3_cleanup_key_block(s);

                if (s->init_buf != NULL) {
                    BUF_MEM_free(s->init_buf);
                    s->init_buf = NULL;
                }

                if (!(s->s3->flags & SSL3_FLAGS_POP_BUFFER)) {
                    ssl_free_wbio_buffer(s);
                }
                /* else do it later */

                s->init_num = 0;
                s->quiet_shutdown = 0;

                ssl_update_cache(s, SSL_SESS_CACHE_CLIENT);
                if (s->hit) {
                    s->ctx->sess_hit++;
                }
                s->ctx->sess_connect_good++;
            }

            ret = 1;
            /* s->server=0; */
            s->handshake_func = SSL_connect;

            if (cb != NULL) {
                cb(s, SSL_CB_HANDSHAKE_DONE, 1);
            }

            goto end;

        default:
#line 416 /* the line number is part of the binary */
            SSLerr(132, 255);
            ret = -1;
            goto end;
            /* break; */
        }

        /* did we do anything */
        if (!s->s3->tmp.reuse_message && !skip) {
            if (s->debug) {
                s->rwstate = SSL_WRITING;
                ret = BIO_flush(s->wbio);
                if (ret <= 0) {
                    if (BIO_should_write(s->wbio)) {
                        s->s3->tmp.next_state = s->state;
                        s->saved_state = state;
                        s->state = SSL3_ST_CW_FLUSH;
                    }
                    goto end;
                }
                if (ret <= 0) {
                    goto end;
                }
                s->rwstate = SSL_NOTHING;
            }

            if ((cb != NULL) && (s->state != state)) {
                new_state = s->state;
                s->state = state;
                cb(s, SSL_CB_CONNECT_LOOP, 1);
                s->state = new_state;
            }
        }
        skip = 0;
    }
end:
    if (cb != NULL) {
        cb(s, SSL_CB_CONNECT_EXIT, ret);
    }
    s->in_handshake--;
    return (ret);
}

// src: OPENBN ref/sslc-2.1.0/ssl/s3_clnt.c ssl3_client_hello
#line 494

int ssl3_client_hello(s)
SSL *s;
{
    unsigned char *buf;
    unsigned char *p, *d;
    int i;
    void *Time;
    unsigned long l;

    buf = (unsigned char *)s->init_buf->data;
    if (s->state == SSL3_ST_CW_CLNT_HELLO_A) {
        if ((s->session == NULL) || (s->session->ssl_version != s->version) || s->session->not_resumable) {
            if (!ssl_get_new_session(s, 0)) {
                goto err;
            }
        }
        /* else use the pre-loaded session */

        /* SSL-C: the time is an R_TIME_OBJ exported in 8 bytes (format 3),
         * of which the low 4 are kept; the rest comes from the fork's generator */
        p = s->s3->client_random;
        Time = R_time_new();
        R_time_export(Time, 3, p, 8);
        p[0] = p[4];
        p[1] = p[5];
        p[2] = p[6];
        p[3] = p[7];
        p += 4;
        R_rand_bytes(R_rand_get_default(), p, SSL3_RANDOM_SIZE - 4);
        R_time_free(Time);

        /* Do the message type and length last */
        d = p = &(buf[4]);

        *(p++) = s->version >> 8;
        *(p++) = s->version & 0xff;
        s->client_version = s->version;

        /* Random stuff */
        memcpy(p, s->s3->client_random, SSL3_RANDOM_SIZE);
        p += SSL3_RANDOM_SIZE;

        if (s->quiet_shutdown) {
            i = 0;
        } else {
            i = s->session->session_id_length;
        }
        *(p++) = i;
        if (i != 0) {
            memcpy(p, s->session->session_id, i);
            p += i;
        }

        /* Ciphers supported */
        i = ssl_cipher_list_to_bytes(s, SSL_get_ciphers(s), &(p[2]));
        if (i == 0) {
#line 524 /* the line number is part of the binary */
            SSLerr(131, 181);
            goto err;
        }
        s2n(i, p);
        p += i;

        /* hardwire in the NULL compression algorithm. */
        *(p++) = 1;
        *(p++) = 0;

        l = (p - d);
        d = buf;
        *(d++) = SSL3_MT_CLIENT_HELLO;
        l2n3(l, d);

        s->state = SSL3_ST_CW_CLNT_HELLO_B;
        /* number of bytes to write */
        s->init_num = p - buf;
        s->init_off = 0;
    }

    /* SSL3_ST_CW_CLNT_HELLO_B */
    return (ssl3_do_write(s, SSL3_RT_HANDSHAKE));
err:
    return (-1);
}

// src: OPENBN ref/sslc-2.1.0/ssl/s3_clnt.c ssl3_get_server_hello
#line 582

int ssl3_get_server_hello(s)
SSL *s;
{
    STACK *sk;
    SSL_CIPHER *c;
    unsigned char *p, *d;
    int i, al, ok;
    unsigned int j;
    long n;

    n = ssl3_get_message(s, SSL3_ST_CR_SRVR_HELLO_A, SSL3_ST_CR_SRVR_HELLO_B, SSL3_MT_SERVER_HELLO,
        /* SSL-C: the limit is 1024, not 300. */
                         1024, &ok);

    if (!ok) {
        return ((int)n);
    }
    d = p = (unsigned char *)s->init_buf->data;

    if ((p[0] != (s->version >> 8)) || (p[1] != (s->version & 0xff))) {
#line 574 /* the line number is part of the binary */
        SSLerr(SSL_F_SSL3_GET_SERVER_HELLO, SSL_R_WRONG_SSL_VERSION);
        s->version = (s->version & 0xff00) | p[1];
        al = SSL_AD_PROTOCOL_VERSION;
        goto f_err;
    }
    p += 2;

    /* load the server hello data */
    /* load the server random */
    memcpy(s->s3->server_random, p, SSL3_RANDOM_SIZE);
    p += SSL3_RANDOM_SIZE;

    /* get the session-id */
    j = *(p++);

    /* SSL-C: the error is for an id longer than 32 bytes. */
    if ((j != 0) && (j > SSL3_SESSION_ID_SIZE)) {
        al = SSL_AD_ILLEGAL_PARAMETER;

#line 592 /* the line number is part of the binary */
        SSLerr(SSL_F_SSL3_GET_SERVER_HELLO, SSL_R_RCOM_SESSION_ID_TOO_LONG);
        goto f_err;
    }
    if ((j != 0) && (j == s->session->session_id_length) && (memcmp(p, s->session->session_id, j) == 0)) {
        s->hit = 1;
    } else    /* a miss or crap from the other end */
    {
        /* If we were trying for session-id reuse, make a new
         * SSL_SESSION so we don't stuff up other people */
        s->hit = 0;
        if (s->session->session_id_length > 0) {
            if (!ssl_get_new_session(s, 0)) {
                al = SSL_AD_INTERNAL_ERROR;
                goto f_err;
            }
        }
        s->session->session_id_length = j;
        memcpy(s->session->session_id, p, j); /* j could be 0 */
    }
    p += j;
    c = ssl_get_cipher_by_char(s, p);
    if (c == NULL) {
        /* unknown cipher */
        al = SSL_AD_ILLEGAL_PARAMETER;

#line 620 /* the line number is part of the binary */
        SSLerr(SSL_F_SSL3_GET_SERVER_HELLO, SSL_R_UNKNOWN_CIPHER_RETURNED);
        goto f_err;
    }
    p += ssl_put_cipher_by_char(s, NULL, NULL);

    sk = ssl_get_ciphers_by_id(s);
    i = sk_find(sk, (char *)c);
    if (i < 0) {
        /* we did not say we would use this cipher */
        al = SSL_AD_ILLEGAL_PARAMETER;

#line 631 /* the line number is part of the binary */
        SSLerr(SSL_F_SSL3_GET_SERVER_HELLO, SSL_R_WRONG_CIPHER_RETURNED);
        goto f_err;
    }

    if (s->hit && (s->session->cipher != c)) {
        if (!(s->options & SSL_OP_NETSCAPE_REUSE_CIPHER_CHANGE_BUG)) {
            al = SSL_AD_ILLEGAL_PARAMETER;

#line 641 /* the line number is part of the binary */
            SSLerr(SSL_F_SSL3_GET_SERVER_HELLO, SSL_R_OLD_SESSION_CIPHER_NOT_RETURNED);
            goto f_err;
        }
    }
    s->s3->tmp.new_cipher = c;

    /* lets get the compression algorithm */
    j = *(p++);
    if (j != 0) {
        al = SSL_AD_ILLEGAL_PARAMETER;

        SSLerr(SSL_F_SSL3_GET_SERVER_HELLO, SSL_R_UNSUPPORTED_COMPRESSION_ALGORITHM);
        goto f_err;
    }

    if (p != (d + n)) {
        /* wrong packet length */
        al = SSL_AD_DECODE_ERROR;

#line 661 /* the line number is part of the binary */
        SSLerr(SSL_F_SSL3_GET_SERVER_HELLO, SSL_R_BAD_PACKET_LENGTH);
        goto err;
    }

    return (1);
f_err:
    ssl3_send_alert(s, SSL3_AL_FATAL, al);
err:
    return (-1);
}

#line 672 /* the line number is part of the binary */

int ssl3_get_server_certificate();

#line 820 /* the line number is part of the binary */

int ssl3_get_key_exchange();

int ssl3_get_certificate_request();

int ssl3_get_server_done();

int ssl3_send_client_key_exchange();

/* SSL-C: the return value of cert_verify_mac is checked. */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_clnt.c ssl3_send_client_verify
#line 1552

int ssl3_send_client_verify(s)
SSL *s;
{
    unsigned char *p, *d;
    unsigned char data[MD5_DIGEST_LENGTH + SHA_DIGEST_LENGTH];
    EVP_PKEY *pkey;
    int i = 0;
    unsigned long n;
#ifndef NO_DSA
    int j;
#endif

    if (s->state == SSL3_ST_CW_CERT_VRFY_A) {
        d = (unsigned char *)s->init_buf->data;
        p = &(d[4]);
        pkey = s->cert->key->privatekey;

        if (!s->method->ssl3_enc->cert_verify_mac(s, (s->s3->finish_dgst2), &(data[MD5_DIGEST_LENGTH]))) {
            goto err;
        }

#ifndef NO_RSA
        if (pkey->type == EVP_PKEY_RSA) {
            if (!s->method->ssl3_enc->cert_verify_mac(s, (s->s3->finish_dgst1), &(data[0]))) {
                goto err;
            }
            i = RSA_private_encrypt(MD5_DIGEST_LENGTH + SHA_DIGEST_LENGTH, data, &(p[2]), pkey->pkey.rsa,
                                    RSA_PKCS1_PADDING);
            if (i <= 0) {
#line 1555 /* the line number is part of the binary */
                SSLerr(154, 2052);
                goto err;
            }
            s2n(i, p);
            n = i + 2;
        } else
#endif
#ifndef NO_DSA
            if (pkey->type == EVP_PKEY_DSA) {
            if (!DSA_sign(pkey->save_type, &(data[MD5_DIGEST_LENGTH]), SHA_DIGEST_LENGTH, &(p[2]), (unsigned int *)&j,
                          pkey->pkey.dsa)) {
                SSLerr(154, 2058);
                goto err;
            }
            s2n(j, p);
            n = j + 2;
        } else
#endif
        {
            SSLerr(154, 157);
            goto err;
        }
        *(d++) = SSL3_MT_CERTIFICATE_VERIFY;
        l2n3(n, d);

        s->init_num = (int)n + 4;
        s->init_off = 0;
    }
    return (ssl3_do_write(s, SSL3_RT_HANDSHAKE));
err:
    return (-1);
}

int ssl3_send_client_certificate();

int ssl3_check_cert_and_algorithm();
