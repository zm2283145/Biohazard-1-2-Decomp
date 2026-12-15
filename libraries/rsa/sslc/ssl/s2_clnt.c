// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > s2_clnt.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s2_clnt.c).
   The SSL 2 client handshake: ssl2_connect's state machine, CLIENT-HELLO, the master key exchange, the client
   certificate reply and the server's verify message. */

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

int get_server_finished(SSL *s);

int get_server_verify(SSL *s);

int get_server_hello(SSL *s);

int client_hello(SSL *s);

int client_master_key(SSL *s);

int client_finished(SSL *s);

int client_certificate(SSL *s);

int ssl_rsa_public_encrypt(CERT *c, int len, unsigned char *from, unsigned char *to, int padding);

#else

int get_server_finished();

int get_server_verify();

int get_server_hello();

int client_hello();

int client_master_key();

int client_finished();

int client_certificate();

int ssl_rsa_public_encrypt();

#endif
#define BREAK   break

// src: OPENBN ref/sslc-2.1.0/ssl/s2_clnt.c ssl2_connect
#line 116

int ssl2_connect(s)
SSL *s;
{
    BUF_MEM *buf = NULL;
    int ret = -1;
    void (*cb)() = NULL;
    int new_state, state;

    R_rand_add_entropy(R_rand_get_default(), 2);
    ERR_clear_error();
    clear_sys_error();

    if (s->info_callback != NULL) {
        cb = s->info_callback;
    } else if (s->ctx->info_callback != NULL) {
        cb = s->ctx->info_callback;
    }

    /* init things to blank */
    s->in_handshake++;

    for (;;) {
        state = s->state;

        switch (s->state) {
        case SSL_ST_BEFORE:
        case SSL_ST_CONNECT:
        case SSL_ST_BEFORE | SSL_ST_CONNECT:
        case SSL_ST_OK | SSL_ST_CONNECT:

            s->new_session = 0;

            if (cb != NULL) {
                cb(s, SSL_CB_HANDSHAKE_START, 1);
            }

            s->version = SSL2_VERSION;
            s->type = SSL_ST_CONNECT;

            buf = s->init_buf;
            if ((buf == NULL) && ((buf = BUF_MEM_new()) == NULL)) {
                ret = -1;
                goto end;
            }
            if (!BUF_MEM_grow(buf, 2048)) {
                ret = -1;
                goto end;
            }
            s->init_buf = buf;
            s->init_num = 0;
            s->state = SSL2_ST_SEND_CLIENT_HELLO_A;
            s->ctx->sess_connect++;
            s->handshake_func = SSL_connect;
            if (!ssl2_setup_buffers(s)) {
                ret = -1;
                goto end;
            }
            BREAK;

        case SSL2_ST_SEND_CLIENT_HELLO_A:
        case SSL2_ST_SEND_CLIENT_HELLO_B:
            s->shutdown = 0;
            ret = client_hello(s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            s->state = SSL2_ST_GET_SERVER_HELLO_A;
            BREAK;

        case SSL2_ST_GET_SERVER_HELLO_A:
        case SSL2_ST_GET_SERVER_HELLO_B:
            ret = get_server_hello(s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            if (!s->hit) /* new session */
            {
                s->state = SSL2_ST_SEND_CLIENT_MASTER_KEY_A;
                BREAK;
            } else {
                s->state = SSL2_ST_CLIENT_START_ENCRYPTION;
                break;
            }

        case SSL2_ST_SEND_CLIENT_MASTER_KEY_A:
        case SSL2_ST_SEND_CLIENT_MASTER_KEY_B:
            ret = client_master_key(s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            s->state = SSL2_ST_CLIENT_START_ENCRYPTION;
            break;

        case SSL2_ST_CLIENT_START_ENCRYPTION:
            /* Ok, we now have all the stuff needed to
             * start encrypting, so lets fire it up :-) */
            if (!ssl2_enc_init(s, 1)) {
                ret = -1;
                goto end;
            }
            s->s2->clear_text = 0;
            s->state = SSL2_ST_SEND_CLIENT_FINISHED_A;
            break;

        case SSL2_ST_SEND_CLIENT_FINISHED_A:
        case SSL2_ST_SEND_CLIENT_FINISHED_B:
            ret = client_finished(s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            s->state = SSL2_ST_GET_SERVER_VERIFY_A;
            break;

        case SSL2_ST_GET_SERVER_VERIFY_A:
        case SSL2_ST_GET_SERVER_VERIFY_B:
            ret = get_server_verify(s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            s->state = SSL2_ST_GET_SERVER_FINISHED_A;
            break;

        case SSL2_ST_GET_SERVER_FINISHED_A:
        case SSL2_ST_GET_SERVER_FINISHED_B:
            ret = get_server_finished(s);
            if (ret <= 0) {
                goto end;
            }
            break;

        case SSL2_ST_SEND_CLIENT_CERTIFICATE_A:
        case SSL2_ST_SEND_CLIENT_CERTIFICATE_B:
        case SSL2_ST_SEND_CLIENT_CERTIFICATE_C:
        case SSL2_ST_SEND_CLIENT_CERTIFICATE_D:
        case SSL2_ST_X509_GET_CLIENT_CERTIFICATE:
            ret = client_certificate(s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            s->state = SSL2_ST_GET_SERVER_FINISHED_A;
            break;

        case SSL_ST_OK:
            if (s->init_buf != NULL) {
                BUF_MEM_free(s->init_buf);
                s->init_buf = NULL;
            }
            s->init_num = 0;
        /*  ERR_clear_error();*/

            /* If we want to cache session-ids in the client
             * and we sucessfully add the session-id to the
             * cache, and there is a callback, then pass it out.
             * 26/11/96 - eay - only add if not a re-used session.
             */

            ssl_update_cache(s, SSL_SESS_CACHE_CLIENT);
            if (s->hit) {
                s->ctx->sess_hit++;
            }

            ret = 1;
            /* s->server=0; */
            s->ctx->sess_connect_good++;

            if (cb != NULL) {
                cb(s, SSL_CB_HANDSHAKE_DONE, 1);
            }

            goto end;
        default:
#line 233 /* the line number is part of the binary */
            SSLerr(123, 255);
            return (-1);
            /* break; */
        }

        if ((cb != NULL) && (s->state != state)) {
            new_state = s->state;
            s->state = state;
            cb(s, SSL_CB_CONNECT_LOOP, 1);
            s->state = new_state;
        }
    }
end:
    s->in_handshake--;
    if (cb != NULL) {
        cb(s, SSL_CB_CONNECT_EXIT, ret);
    }
    return (ret);
}

int get_server_hello();

// src: OPENBN ref/sslc-2.1.0/ssl/s2_clnt.c client_hello
#line 475

int client_hello(s)
SSL *s;
{
    unsigned char *buf;
    unsigned char *p, *d;
/*  CIPHER **cipher;*/
    int i, n, j;
    void (*acb)() = NULL;
    void *acbarg = NULL;

    buf = (unsigned char *)s->init_buf->data;
    if (s->state == SSL2_ST_SEND_CLIENT_HELLO_A) {
        if ((s->session == NULL) || (s->session->ssl_version != s->version) || (s->session->not_resumable)) {
            if (!ssl_get_new_session(s, 0)) {
                ssl2_return_error(s, SSL2_PE_UNDEFINED_ERROR);
                return (-1);
            }
        }
        /* else use the pre-loaded session */

        p = buf;                  /* header */
        d = p + 9;                  /* data section */
        *(p++) = SSL2_MT_CLIENT_HELLO;        /* type */
        s2n(SSL2_CLIENT_VERSION, p);     /* version */
        n = j = 0;

        n = ssl_cipher_list_to_bytes(s, SSL_get_ciphers(s), d);
        d += n;

        if (n == 0) {
            /* SSL-C: the fork's alert callback before the SSLerr */
            if (s->alert_info_cb != NULL) {
                acb = s->alert_info_cb;
                acbarg = s->alert_info_cb_arg;
            } else if (s->ctx->ctx_alert_info_cb != NULL) {
                acb = s->ctx->ctx_alert_info_cb;
                acbarg = s->ctx->ctx_alert_info_cb_arg;
            }
            if (acb != NULL) {
                acb(s, SSL_CB_WRITE_ALERT, 1, acbarg);
            }
#line 489 /* the line number is part of the binary */
            SSLerr(SSL_F_CLIENT_HELLO, 181 /* RCOM */);
            return (-1);
        }

        s2n(n, p);           /* cipher spec num bytes */

        if ((s->session->session_id_length > 0) && (s->session->session_id_length <= SSL2_MAX_SSL_SESSION_ID_LENGTH)) {
            i = s->session->session_id_length;
            s2n(i, p);       /* session id length */
            memcpy(d, s->session->session_id, (unsigned int)i);
            d += i;
        } else {
            s2n(0, p);
        }

        s->s2->challenge_length = SSL2_CHALLENGE_LENGTH;
        s2n(SSL2_CHALLENGE_LENGTH, p);       /* challenge length */
        /*challenge id data*/
        R_rand_bytes(R_rand_get_default(), s->s2->challenge, SSL2_CHALLENGE_LENGTH);
        memcpy(d, s->s2->challenge, SSL2_CHALLENGE_LENGTH);
        d += SSL2_CHALLENGE_LENGTH;

        s->state = SSL2_ST_SEND_CLIENT_HELLO_B;
        s->init_num = d - buf;
        s->init_off = 0;
    }
    /* SSL2_ST_SEND_CLIENT_HELLO_B */
    return (ssl2_do_write(s));
}

// src: OPENBN ref/sslc-2.1.0/ssl/s2_clnt.c client_master_key
#line 560

int client_master_key(s)
SSL *s;
{
    unsigned char *buf;
    unsigned char *p, *d;
    int clear, enc, karg, i;
    SSL_SESSION *sess;
    EVP_CIPHER *c;
    EVP_MD *md;
    void *rng = R_rand_get_default();

    buf = (unsigned char *)s->init_buf->data;
    if (s->state == SSL2_ST_SEND_CLIENT_MASTER_KEY_A) {
        if (!ssl_cipher_get_evp(s->session->cipher, &c, &md)) {
            ssl2_return_error(s, SSL2_PE_NO_CIPHER);
#line 543 /* the line number is part of the binary */
            SSLerr(SSL_F_CLIENT_MASTER_KEY, 206 /* RCOM */);
            return (-1);
        }
        sess = s->session;
        p = buf;
        d = p + 10;
        *(p++) = SSL2_MT_CLIENT_MASTER_KEY;/* type */

        i = ssl_put_cipher_by_char(s, sess->cipher, p);
        p += i;

        /* make key_arg data */
        i = EVP_CIPHER_iv_length(c);
        sess->key_arg_length = i;
        if (i > 0) {
            R_rand_bytes(rng, sess->key_arg, i);
        }

        /* make a master key */
        i = EVP_CIPHER_key_length(c);
        sess->master_key_length = i;
        if (i > 0) {
            R_rand_bytes(rng, sess->master_key, i);
        }

        /* SSL-C: the encrypted length is the low byte of
         * algorithm2 (0 = the whole key) */
        enc = (int)(sess->cipher->algorithm2 & 0xff);
        if (enc == 0) {
            enc = i;
        }

        if (i < enc) {
            ssl2_return_error(s, SSL2_PE_UNDEFINED_ERROR);
#line 571 /* the line number is part of the binary */
            SSLerr(SSL_F_CLIENT_MASTER_KEY, SSL_R_CIPHER_TABLE_SRC_ERROR);
            return (-1);
        }
        clear = i - enc;
        s2n(clear, p);
        memcpy(d, sess->master_key, (unsigned int)clear);
        d += clear;

        enc = ssl_rsa_public_encrypt(sess->cert, enc, &(sess->master_key[clear]), d,
                                     (s->s2->ssl2_rollback) ? RSA_SSLV23_PADDING : RSA_PKCS1_PADDING);
        if (enc <= 0) {
            ssl2_return_error(s, SSL2_PE_UNDEFINED_ERROR);
            SSLerr(SSL_F_CLIENT_MASTER_KEY, 208 /* RCOM */);
            return (-1);
        }
        /* SSL-C: the PKCS1_CHECK block of OpenSSL is compiled in
         * (SSL_OP_PKCS1_CHECK_1 = 0x08000000, _2 = 0x10000000) */
        if (s->options & 0x08000000L) {
            d[1]++;
        }
        if (s->options & 0x10000000L) {
            sess->master_key[clear]++;
        }
        s2n(enc, p);
        d += enc;
        karg = sess->key_arg_length;
        s2n(karg, p); /* key arg size */
        memcpy(d, sess->key_arg, (unsigned int)karg);
        d += karg;

        s->state = SSL2_ST_SEND_CLIENT_MASTER_KEY_B;
        s->init_num = d - buf;
        s->init_off = 0;
    }

    /* SSL2_ST_SEND_CLIENT_MASTER_KEY_B */
    return (ssl2_do_write(s));
}

int client_finished();

/* read the data and then respond */
// src: OPENBN ref/sslc-2.1.0/ssl/s2_clnt.c client_certificate
#line 667

int client_certificate(s)
SSL *s;
{
    unsigned char *buf;
    unsigned char *p, *d, *q;
    int i;
    unsigned int n;
    int cert_ch_len = 0;
    unsigned char *cert_ch;
    void (*acb)() = NULL;
    void *acbarg = NULL;
    int no_cert = 0;

    buf = (unsigned char *)s->init_buf->data;
    cert_ch = &(buf[2]);

    /* We have a cert associated with the SSL, so attach it to
     * the session if it does not have one */

    if (s->state == SSL2_ST_SEND_CLIENT_CERTIFICATE_A) {
        i = ssl2_read(s, (char *)&(buf[s->init_num]), SSL2_MAX_CERT_CHALLENGE_LENGTH + 1 - s->init_num);
        if (i < (SSL2_MIN_CERT_CHALLENGE_LENGTH + 1 - s->init_num)) {
            return (ssl2_part_read(s, SSL_F_CLIENT_CERTIFICATE, i));
        }

        /* type=buf[0]; */
        /* type eq x509 */
        if (buf[1] != SSL2_AT_MD5_WITH_RSA_ENCRYPTION) {
            ssl2_return_error(s, SSL2_PE_UNSUPPORTED_CERTIFICATE_TYPE);
            SSLerr(SSL_F_CLIENT_CERTIFICATE, SSL_R_BAD_AUTHENTICATION_TYPE);
            return (-1);
        }
        cert_ch_len = i - 1;

        if ((s->cert == NULL) || (s->cert->key->x509 == NULL) || (s->cert->key->privatekey == NULL)) {
            s->state = SSL2_ST_X509_GET_CLIENT_CERTIFICATE;
        } else {
            s->state = SSL2_ST_SEND_CLIENT_CERTIFICATE_C;
        }
    }

    if (s->state == SSL2_ST_X509_GET_CLIENT_CERTIFICATE) {
        X509 *x509 = NULL;
        EVP_PKEY *pkey = NULL;

        /* If we get an error we need to
         * ssl->rwstate=SSL_X509_LOOKUP;
         * return(error);
         * We should then be retried when things are ok and we
         * can get a cert or not */

        i = 0;
        if (s->ctx->client_cert_cb != NULL) {
            i = s->ctx->client_cert_cb(s, &(x509), &(pkey));
        }

        if (i < 0) {
            s->rwstate = SSL_X509_LOOKUP;
            return (-1);
        }
        s->rwstate = SSL_NOTHING;

        if ((i == 1) && (pkey != NULL) && (x509 != NULL)) {
            s->state = SSL2_ST_SEND_CLIENT_CERTIFICATE_C;
            if (!SSL_use_certificate(s, x509) || !SSL_use_PrivateKey(s, pkey)) {
                i = 0;
            }
            SSLCERT_free(x509);
            SSLCERT_PKEY_free(pkey);
        } else if (i == 1) {
            if (x509 != NULL) {
                SSLCERT_free(x509);
            }
            if (pkey != NULL) {
                SSLCERT_PKEY_free(pkey);
            }
            SSLerr(SSL_F_CLIENT_CERTIFICATE, SSL_R_BAD_DATA_RETURNED_BY_CALLBACK);
            i = 0;
        }

        if (i == 0) {
            /* We have no client certificate to respond with
             * so send the correct error message back */
            s->state = SSL2_ST_SEND_CLIENT_CERTIFICATE_B;
            p = buf;
            *(p++) = SSL2_MT_ERROR;
            s2n(SSL2_PE_NO_CERTIFICATE, p);
            s->init_off = 0;
            s->init_num = 3;
            no_cert = 1;
            /* Write is done at the end */
        }
    }

    if (s->state == SSL2_ST_SEND_CLIENT_CERTIFICATE_B) {
        i = ssl2_do_write(s);
        /* SSL-C: the "no certificate" alert goes to the fork's callback */
        if (no_cert == 1) {
            if (s->alert_info_cb != NULL) {
                acb = s->alert_info_cb;
                acbarg = s->alert_info_cb_arg;
            } else if (s->ctx->ctx_alert_info_cb != NULL) {
                acb = s->ctx->ctx_alert_info_cb;
                acbarg = s->ctx->ctx_alert_info_cb_arg;
            }
            if (acb != NULL) {
                acb(s, SSL_CB_WRITE_ALERT, SSL2_PE_NO_CERTIFICATE, acbarg);
            }
        }
        return (i);
    }

    if (s->state == SSL2_ST_SEND_CLIENT_CERTIFICATE_C) {
        /* SSL-C: the digest context is the fork's md_ctx, and
         * the certificates go through SSLCERT_to_binary */
        /* ok, now we calculate the checksum
         * do it first so we can reuse buf :-) */
        if (!EVP_SignInit(s->md_ctx, s->ctx->rsa_md5)) {
            goto err;
        }
        EVP_SignUpdate(s->md_ctx, s->s2->key_material, (unsigned int)s->s2->key_material_length);
        EVP_SignUpdate(s->md_ctx, cert_ch, (unsigned int)cert_ch_len);
        p = buf;
        n = SSLCERT_to_binary(s->session->cert->key->x509, &p);
        EVP_SignUpdate(s->md_ctx, buf, (unsigned int)n);

        p = buf;
        d = p + 6;
        *(p++) = SSL2_MT_CLIENT_CERTIFICATE;
        *(p++) = SSL2_CT_X509_CERTIFICATE;
        q = d;
        n = SSLCERT_to_binary(s->cert->key->x509, &d);
        s2n(n, p);

        if (EVP_SignFinal(s->md_ctx, d, &n, s->cert->key->privatekey) <= 0) {
            goto err;
        }
        s2n(n, p);
        d += n;

        s->state = SSL2_ST_SEND_CLIENT_CERTIFICATE_D;
        s->init_num = d - buf;
        s->init_off = 0;
    }
    /* if (s->state == SSL2_ST_SEND_CLIENT_CERTIFICATE_D) */
    return (ssl2_do_write(s));
err:
    return (-1);
}

#line 799 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s2_clnt.c get_server_verify
#line 833

int get_server_verify(s)
SSL *s;
{
    unsigned char *p;
    int i;

    p = (unsigned char *)s->init_buf->data;
    if (s->state == SSL2_ST_GET_SERVER_VERIFY_A) {
        i = ssl2_read(s, (char *)&(p[s->init_num]), 1 - s->init_num);
        if (i < (1 - s->init_num)) {
            return (ssl2_part_read(s, SSL_F_GET_SERVER_VERIFY, i));
        }

        s->state = SSL2_ST_GET_SERVER_VERIFY_B;
        s->init_num = 0;
        if (*p != SSL2_MT_SERVER_VERIFY) {
            if (p[0] != SSL2_MT_ERROR) {
                ssl2_return_error(s, SSL2_PE_UNDEFINED_ERROR);
                SSLerr(SSL_F_GET_SERVER_VERIFY, SSL_R_READ_WRONG_PACKET_TYPE);
            } else {
                SSLerr(SSL_F_GET_SERVER_VERIFY, SSL_R_PEER_ERROR);
            }
            return (-1);
        }
    }

    i = ssl2_read(s, (char *)&(p[s->init_num]), (unsigned int)s->s2->challenge_length - s->init_num);
    if (i < ((int)s->s2->challenge_length - s->init_num)) {
        return (ssl2_part_read(s, SSL_F_GET_SERVER_VERIFY, i));
    }
    if (memcmp(p, s->s2->challenge, (unsigned int)s->s2->challenge_length) != 0) {
        ssl2_return_error(s, SSL2_PE_UNDEFINED_ERROR);
        SSLerr(SSL_F_GET_SERVER_VERIFY, SSL_R_CHALLENGE_IS_DIFFERENT);
        return (-1);
    }
    return (1);
}

int get_server_finished();

#line 1016 /* the line number is part of the binary */

int ssl_rsa_public_encrypt();
