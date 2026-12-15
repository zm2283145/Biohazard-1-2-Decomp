// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > s3_clnt_get_server_certificate.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_clnt.c).
   The client's handling of the server's flight: its certificate chain, the key exchange parameters and their
   signature, the certificate request, and the check that what arrived suits the chosen cipher. */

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

int ssl3_get_certificate_request(SSL *s);

int ca_dn_cmp(X509_NAME **a, X509_NAME **b);

int ssl3_get_key_exchange(SSL *s);

int ssl3_get_server_certificate(SSL *s);

int ssl3_check_cert_and_algorithm(SSL *s);

#else

int ssl3_get_certificate_request();

int ca_dn_cmp();

int ssl3_get_key_exchange();

int ssl3_get_server_certificate();

int ssl3_check_cert_and_algorithm();

#endif
#line 672 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s3_clnt.c ssl3_get_server_certificate
#line 672

/* @bug: a bad public key sends SSL3_AL_FATAL as the alert description. SSLeay does the same. */
int ssl3_get_server_certificate(s)
SSL *s;
{
    int al, i, ok, ret = -1;
    unsigned long n, nc, llen, l;
    X509 *x = NULL;
    unsigned char *p, *d, *q;
    STACK *sk = NULL;
    CERT *c;
    EVP_PKEY *pkey = NULL;

    /* RCOM/SSL-C: limite impostabile, come in ssl3_get_certificate_request */
    if (s->max_cert_list == 0) {
        l = 1024 * 100;
    } else {
        l = s->max_cert_list;
    }
    n = ssl3_get_message(s, SSL3_ST_CR_CERT_A, SSL3_ST_CR_CERT_B, -1, l, &ok);

    if (!ok) {
        return ((int)n);
    }

    if (s->s3->tmp.message_type == SSL3_MT_SERVER_KEY_EXCHANGE) {
        s->s3->tmp.reuse_message = 1;
        return (1);
    }

    if (s->s3->tmp.message_type != SSL3_MT_CERTIFICATE) {
        al = SSL_AD_UNEXPECTED_MESSAGE;
        SSLerr(SSL_F_SSL3_GET_SERVER_CERTIFICATE, SSL_R_BAD_MESSAGE_TYPE);
        goto f_err;
    }
    d = p = (unsigned char *)s->init_buf->data;

    if ((sk = sk_new_null()) == NULL) {
        SSLerr(SSL_F_SSL3_GET_SERVER_CERTIFICATE, ERR_R_MALLOC_FAILURE);
        goto err;
    }

    n2l3(p, llen);
    if (llen + 3 != n) {
        al = SSL_AD_DECODE_ERROR;
        SSLerr(SSL_F_SSL3_GET_SERVER_CERTIFICATE, SSL_R_LENGTH_MISMATCH);
        goto f_err;
    }
    for (nc = 0; nc < llen;) {
        n2l3(p, l);
        if ((l + nc + 3) > llen) {
            al = SSL_AD_DECODE_ERROR;
            SSLerr(SSL_F_SSL3_GET_SERVER_CERTIFICATE, SSL_R_CERT_LENGTH_MISMATCH);
            goto f_err;
        }

        q = p;
        x = SSLCERT_from_binary(NULL, &q, l);
        if (x == NULL) {
            al = SSL_AD_BAD_CERTIFICATE;
            SSLerr(SSL_F_SSL3_GET_SERVER_CERTIFICATE, ERR_R_ASN1_LIB);
            goto f_err;
        }
        if (q != (p + l)) {
            al = SSL_AD_DECODE_ERROR;
            SSLerr(SSL_F_SSL3_GET_SERVER_CERTIFICATE, SSL_R_CERT_LENGTH_MISMATCH);
            goto f_err;
        }
        if (!sk_push(sk, (char *)x)) {
            SSLerr(SSL_F_SSL3_GET_SERVER_CERTIFICATE, ERR_R_MALLOC_FAILURE);
            goto err;
        }
        x = NULL;
        nc += l + 3;
        p = q;
    }

    i = ssl_verify_cert_chain(s, sk);
    if ((s->verify_mode != SSL_VERIFY_NONE) && (!i)) {
        al = ssl_verify_alarm_type(s->verify_result);
        SSLerr(SSL_F_SSL3_GET_SERVER_CERTIFICATE, SSL_R_CERTIFICATE_VERIFY_FAILED);
        goto f_err;
    }

    c = ssl_cert_new();
    if (c == NULL) {
        goto err;
    }

    if (s->session->cert) {
        ssl_cert_free(s->session->cert);
    }
    s->session->cert = c;

    c->cert_chain = sk;
    x = (X509 *)sk_value(sk, 0);
    sk = NULL;

    pkey = SSLCERT_get_pubkey(x);

    if ((pkey == NULL) || SSL_EVP_PKEY_missing_parameters(pkey)) {
        x = NULL;
        al = SSL3_AL_FATAL;
        SSLerr(SSL_F_SSL3_GET_SERVER_CERTIFICATE, 239 /* RCOM */);
        goto f_err;
    }

    i = ssl_cert_type(x, pkey);
    if (i < 0) {
        x = NULL;
        al = SSL3_AL_FATAL;
        SSLerr(SSL_F_SSL3_GET_SERVER_CERTIFICATE, 247 /* RCOM */);
        goto f_err;
    }

    c->cert_type = i;
    SSLCERT_reference_inc(x);
    if (c->pkeys[i].x509 != NULL) {
        SSLCERT_free(c->pkeys[i].x509);
    }
    c->pkeys[i].x509 = x;
    c->key = &(c->pkeys[i]);

    if ((s->session != NULL) && (s->session->peer != NULL)) {
        SSLCERT_free(s->session->peer);
    }
    SSLCERT_reference_inc(x);
    s->session->peer = x;

    x = NULL;
    ret = 1;

    if (0) {
    f_err:
        ssl3_send_alert(s, SSL3_AL_FATAL, al);
    }
err:
    if (x != NULL) {
        SSLCERT_free(x);
    }
    if (sk != NULL) {
        sk_pop_free(sk, SSLCERT_free);
    }
    return (ret);
}

#line 820 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s3_clnt.c ssl3_get_key_exchange
#line 820

/* @bug: the temporary RSA key made for the server's parameters is leaked when its modulus or exponent is rejected. */
int ssl3_get_key_exchange(s)
SSL *s;
{
#ifndef NO_RSA
    unsigned char *q, md_buf[MD5_DIGEST_LENGTH + SHA_DIGEST_LENGTH];
#endif
    unsigned char *param, *p;
    int al, i, j, param_len, ok;
    long n, alg, alg2, max;
    EVP_PKEY *pkey = NULL;
    RSA *rsa = NULL;
#ifndef NO_DH
    DH *dh = NULL;
#endif

    /* SSL-C: a limit that can be set (SSL_CTRL_SET_RCOM_LIMIT), 100k by
     * default, as in ssl3_get_certificate_request */
    if (s->max_cert_list == 0) {
        max = 1024 * 100;
    } else {
        max = s->max_cert_list;
    }
    n = ssl3_get_message(s, SSL3_ST_CR_KEY_EXCH_A, SSL3_ST_CR_KEY_EXCH_B, -1, max, &ok);

    if (!ok) {
        return ((int)n);
    }

    if (s->s3->tmp.message_type != SSL3_MT_SERVER_KEY_EXCHANGE) {
        s->s3->tmp.reuse_message = 1;
        return (1);
    }

    param = p = (unsigned char *)s->init_buf->data;

    if (s->session->cert != NULL) {
#ifndef NO_RSA
        if (s->session->cert->rsa_tmp != NULL) {
            RSA_free(s->session->cert->rsa_tmp);
            s->session->cert->rsa_tmp = NULL;
        }
        if (s->session->cert->rsa_tmp_b != NULL) {
            RSA_free(s->session->cert->rsa_tmp_b);
            s->session->cert->rsa_tmp_b = NULL;
        }
        if (s->session->cert->rsa_tmp_c != NULL) {
            RSA_free(s->session->cert->rsa_tmp_c);
            s->session->cert->rsa_tmp_c = NULL;
        }
#endif
#ifndef NO_DH
        if (s->session->cert->dh_tmp) {
            DH_free(s->session->cert->dh_tmp);
            s->session->cert->dh_tmp = NULL;
        }
        if (s->session->cert->dh_tmp_b) {
            DH_free(s->session->cert->dh_tmp_b);
            s->session->cert->dh_tmp_b = NULL;
        }
#endif
    } else {
        s->session->cert = ssl_cert_new();
    }

    param_len = 0;
    alg = s->s3->tmp.new_cipher->algorithms;
    alg2 = s->s3->tmp.new_cipher->algorithm2;

#ifndef NO_RSA
    if (alg & SSL_kRSA) {
        if ((rsa = RSA_new()) == NULL) {
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, ERR_R_MALLOC_FAILURE);
            goto err;
        }
        n2s(p, i);
        param_len = i + 2;
        if (param_len > n) {
            al = SSL_AD_DECODE_ERROR;
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, SSL_R_BAD_RSA_MODULUS_LENGTH);
            goto f_err;
        }
        if (!RSA_set(rsa, 16, p, i)) {
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, 2051);
            goto err;
        }
        p += i;

        n2s(p, i);
        param_len += i + 2;
        if (param_len > n) {
            al = SSL_AD_DECODE_ERROR;
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, SSL_R_BAD_RSA_E_LENGTH);
            goto f_err;
        }
        if (!RSA_set(rsa, 17, p, i)) {
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, 2051);
            goto err;
        }
        p += i;
        n -= param_len;

        /* this should be because we are using an export cipher */
        if (alg & SSL_aRSA) {
            pkey = SSLCERT_get_pubkey(s->session->cert->pkeys[SSL_PKEY_RSA_ENC].x509);
        } else {
#line 944 /* the line number is part of the binary */
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, 157);
            goto err;
        }
        /* SSL-C: the temporary key goes in the slot of its length */
        if (alg & SSL_EXP) {
            if ((int)(alg2 & 0xff00) == 0x400) {
                s->session->cert->rsa_tmp_c = rsa;
            } else {
                s->session->cert->rsa_tmp_b = rsa;
            }
        } else {
            s->session->cert->rsa_tmp = rsa;
        }
    } else
#endif
#ifndef NO_DH
        if (alg & SSL_kEDH) {
        if ((dh = DH_new()) == NULL) {
#line 964 /* the line number is part of the binary */
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, 2053);
            goto err;
        }
        n2s(p, i);
        param_len = i + 2;
        if (param_len > n) {
            al = SSL_AD_DECODE_ERROR;
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, SSL_R_BAD_DH_P_LENGTH);
            goto f_err;
        }
        if (DH_set(dh, 1, p, i)) {
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, 2051);
            goto err;
        }
        p += i;

        n2s(p, i);
        param_len += i + 2;
        if (param_len > n) {
            al = SSL_AD_DECODE_ERROR;
#line 990 /* the line number is part of the binary */
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, SSL_R_BAD_DH_G_LENGTH);
            goto f_err;
        }
        if (DH_set(dh, 2, p, i)) {
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, 2051);
            goto err;
        }
        p += i;

        n2s(p, i);
        param_len += i + 2;
        if (param_len > n) {
            al = SSL_AD_DECODE_ERROR;
#line 1008 /* the line number is part of the binary */
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, SSL_R_BAD_DH_PUB_KEY_LENGTH);
            goto f_err;
        }
        if (DH_set(dh, 3, p, i)) {
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, 2051);
            goto err;
        }
        p += i;
        n -= param_len;

#ifndef NO_RSA
        if (alg & SSL_aRSA) {
            pkey = SSLCERT_get_pubkey(s->session->cert->pkeys[SSL_PKEY_RSA_ENC].x509);
        }
#endif
#ifndef NO_DSA
        if (alg & SSL_aDSS) {
            pkey = SSLCERT_get_pubkey(s->session->cert->pkeys[SSL_PKEY_DSA_SIGN].x509);
        }
#endif
        /* else anonymous DH, so no certificate or pkey. */

        if (alg & SSL_EXP) {
            s->session->cert->dh_tmp_b = dh;
        } else {
            s->session->cert->dh_tmp = dh;
        }
        dh = NULL;
    } else if ((alg & SSL_kDHr) || (alg & SSL_kDHd)) {
        al = SSL_AD_ILLEGAL_PARAMETER;
#line 1041 /* the line number is part of the binary */
        SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, 235);
        goto f_err;
    }
#endif
    if (alg & SSL_aFZA) {
        al = SSL_AD_HANDSHAKE_FAILURE;
        SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, 235);
        goto f_err;
    }

    /* p points to the next byte, there are 'n' bytes left */

    /* if it was signed, check the signature */
    if (pkey != NULL) {
        n2s(p, i);
        n -= 2;
        j = SSL_EVP_PKEY_size(pkey);

        if ((i != n) || (n > j) || (n <= 0)) {
            /* wrong packet length */
            al = SSL_AD_DECODE_ERROR;
#line 1067 /* the line number is part of the binary */
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, 264);
            goto f_err;
        }

#ifndef NO_RSA
        if (pkey->type == EVP_PKEY_RSA) {
            int num;

            j = 0;
            q = md_buf;
            for (num = 2; num > 0; num--) {
                if (!EVP_DigestInit(s->md_ctx, (num == 2) ? s->ctx->md5 : s->ctx->sha1)) {
                    al = SSL_AD_INTERNAL_ERROR;
                    goto f_err;
                }
                EVP_DigestUpdate(s->md_ctx, &(s->s3->client_random[0]), SSL3_RANDOM_SIZE);
                EVP_DigestUpdate(s->md_ctx, &(s->s3->server_random[0]), SSL3_RANDOM_SIZE);
                EVP_DigestUpdate(s->md_ctx, param, param_len);
                EVP_DigestFinal(s->md_ctx, q, (unsigned int *)&i);
                q += i;
                j += i;
            }
            i = RSA_public_decrypt((int)n, p, p, pkey->pkey.rsa, RSA_PKCS1_PADDING);
            if (i <= 0) {
                al = SSL_AD_DECRYPT_ERROR;
                SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, SSL_R_BAD_RSA_DECRYPT);
                goto f_err;
            }
            if ((j != i) || (memcmp(p, md_buf, i) != 0)) {
                /* bad signature */
                al = SSL_AD_DECRYPT_ERROR;
                SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, SSL_R_BAD_SIGNATURE);
                goto f_err;
            }
        } else
#endif
#ifndef NO_DSA
            if (pkey->type == EVP_PKEY_DSA) {
            /* lets do DSS */
            if (!EVP_DigestInit(s->md_ctx, s->ctx->dss1)) {
                SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, 2054);
                al = SSL_AD_INTERNAL_ERROR;
                goto f_err;
            }
            EVP_DigestUpdate(s->md_ctx, &(s->s3->client_random[0]), SSL3_RANDOM_SIZE);
            EVP_DigestUpdate(s->md_ctx, &(s->s3->server_random[0]), SSL3_RANDOM_SIZE);
            EVP_DigestUpdate(s->md_ctx, param, param_len);
            if (EVP_VerifyFinal(s->md_ctx, p, (int)n, pkey) <= 0) {
                /* bad signature */
                al = SSL_AD_DECRYPT_ERROR;
                SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, SSL_R_BAD_SIGNATURE);
                goto f_err;
            }
        } else
#endif
        {
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, 157);
            goto err;
        }
    } else {
        /* still data left over */
        if (!(alg & SSL_aNULL)) {
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, 157);
            goto err;
        }
        if (n != 0) {
            al = SSL_AD_DECODE_ERROR;
            SSLerr(SSL_F_SSL3_GET_KEY_EXCHANGE, 153);
            goto f_err;
        }
    }

    return (1);
f_err:
    ssl3_send_alert(s, SSL3_AL_FATAL, al);
err:
#ifndef NO_DH
    if (dh != NULL) {
        DH_free(dh);
    }
#endif
    return (-1);
}

// src: OPENBN ref/sslc-2.1.0/ssl/s3_clnt.c ssl3_get_certificate_request
#line 1165

int ssl3_get_certificate_request(s)
SSL *s;
{
    int ok, ret = 0;
    unsigned long n, nc, l;
    unsigned int llen, ctype_num, i;
    unsigned char *p, *d, *q;
    STACK *ca_sk = NULL;
    X509_NAME *xn = NULL;

    /* SSL-C: the limit of the certificate list can be set
     * (SSL_CTRL_SET_RCOM_LIMIT), 100k by default */
    if (s->max_cert_list == 0) {
        l = 1024 * 100;
    } else {
        l = s->max_cert_list;
    }
    n = ssl3_get_message(s, SSL3_ST_CR_CERT_REQ_A, SSL3_ST_CR_CERT_REQ_B, -1, l, &ok);

    if (!ok) {
        return ((int)n);
    }

    s->s3->tmp.cert_req = 0;

    if (s->s3->tmp.message_type == SSL3_MT_SERVER_DONE) {
        s->s3->tmp.reuse_message = 1;
        return (1);
    }

    if (s->s3->tmp.message_type != SSL3_MT_CERTIFICATE_REQUEST) {
        ssl3_send_alert(s, SSL3_AL_FATAL, SSL_AD_UNEXPECTED_MESSAGE);
#line 1202 /* the line number is part of the binary */
        SSLerr(SSL_F_SSL3_GET_CERTIFICATE_REQUEST, 262 /* RCOM */);
        goto err;
    }

    /* TLS does not like anon-DH with client cert */
    if (s->version > SSL3_VERSION) {
        l = s->s3->tmp.new_cipher->algorithms;
        if (l & SSL_aNULL) {
            ssl3_send_alert(s, SSL3_AL_FATAL, SSL_AD_UNEXPECTED_MESSAGE);
            SSLerr(SSL_F_SSL3_GET_CERTIFICATE_REQUEST, 232 /* RCOM */);
            goto err;
        }
    }

    d = p = (unsigned char *)s->init_buf->data;

    if ((ca_sk = sk_new(ca_dn_cmp)) == NULL) {
#line 1223 /* the line number is part of the binary */
        SSLerr(SSL_F_SSL3_GET_CERTIFICATE_REQUEST, ERR_R_MALLOC_FAILURE);
        goto err;
    }

    /* get the certificate types */
    ctype_num = *(p++);
    if (ctype_num > SSL3_CT_NUMBER) {
        ctype_num = SSL3_CT_NUMBER;
    }
    for (i = 0; i < ctype_num; i++) {
        s->s3->tmp.ctype[i] = p[i];
    }
    p += ctype_num;

    /* get the CA RDNs */
    n2s(p, llen);
    if ((llen + ctype_num + 2 + 1) != n) {
        ssl3_send_alert(s, SSL3_AL_FATAL, SSL_AD_DECODE_ERROR);
#line 1242 /* the line number is part of the binary */
        SSLerr(SSL_F_SSL3_GET_CERTIFICATE_REQUEST, SSL_R_LENGTH_MISMATCH);
        goto err;
    }

    for (nc = 0; nc < llen;) {
        n2s(p, l);
        if ((l + nc + 2) > llen) {
            if ((s->options & SSL_OP_NETSCAPE_CA_DN_BUG)) {
                goto cont; /* netscape bugs */
            }
            ssl3_send_alert(s, SSL3_AL_FATAL, SSL_AD_DECODE_ERROR);
            SSLerr(SSL_F_SSL3_GET_CERTIFICATE_REQUEST, SSL_R_CA_DN_TOO_LONG);
            goto err;
        }

        q = p;

        if ((xn = SSLCERT_NAME_from_binary(NULL, &q, l)) == NULL) {
            /* If netscape tollerance is on, ignore errors */
            if (s->options & SSL_OP_NETSCAPE_CA_DN_BUG) {
                goto cont;
            } else {
                ssl3_send_alert(s, SSL3_AL_FATAL, SSL_AD_DECODE_ERROR);
                SSLerr(SSL_F_SSL3_GET_CERTIFICATE_REQUEST, ERR_R_ASN1_LIB);
                goto err;
            }
        }

        if (q != (p + l)) {
            ssl3_send_alert(s, SSL3_AL_FATAL, SSL_AD_DECODE_ERROR);
            SSLerr(SSL_F_SSL3_GET_CERTIFICATE_REQUEST, SSL_R_CA_DN_LENGTH_MISMATCH);
            goto err;
        }
        if (!sk_push(ca_sk, (char *)xn)) {
            SSLerr(SSL_F_SSL3_GET_CERTIFICATE_REQUEST, ERR_R_MALLOC_FAILURE);
            goto err;
        }

        p += l;
        nc += l + 2;
    }

    if (0) {
    cont:
        ERR_clear_error();
    }

    /* we should setup a certficate to return.... */
    s->s3->tmp.cert_req = 1;
    s->s3->tmp.ctype_num = ctype_num;
    if (s->s3->tmp.ca_names != NULL) {
        sk_pop_free(s->s3->tmp.ca_names, SSLCERT_NAME_free);
    }
    s->s3->tmp.ca_names = ca_sk;
    ca_sk = NULL;

    ret = 1;
err:
    if (ca_sk != NULL) {
        sk_pop_free(ca_sk, SSLCERT_NAME_free);
    }
    return (ret);
}

int ca_dn_cmp();

#define has_bits(i, m)   (((i)&(m)) == (m))

// src: OPENBN ref/sslc-2.1.0/ssl/s3_clnt.c ssl3_check_cert_and_algorithm
#line 1674

/* @bug: the export checks compare RSA_size and DH_size, which are bytes, with a limit in bits, so keys up to eight
   times the export length pass. */
int ssl3_check_cert_and_algorithm(s)
SSL *s;
{
    int i, idx;
    long algs;
    unsigned long alg2;
    EVP_PKEY *pkey = NULL;
    CERT *c;
    RSA *rsa = NULL;
    DH *dh;
    int sig_type;

    c = s->session->cert;

    if (c == NULL) {
#line 1691 /* the line number is part of the binary */
        SSLerr(SSL_F_SSL3_CHECK_CERT_AND_ALGORITHM, 157);
        goto err;
    }

    algs = s->s3->tmp.new_cipher->algorithms;
    alg2 = s->s3->tmp.new_cipher->algorithm2;

    /* we don't have a certificate */
    if (algs & (SSL_aDH | SSL_aNULL)) {
        return (1);
    }

    /* SSL-C: for the export suites the temporary key depends on the
     * allowed length (byte 1 of algorithm2, in bits) */
    if (algs & SSL_EXP) {
        if ((int)(alg2 & 0xff00) == 0x400) {
            rsa = s->session->cert->rsa_tmp_c;
        }
        if (rsa == NULL) {
            rsa = s->session->cert->rsa_tmp_b;
        }
        dh = s->session->cert->dh_tmp_b;
    } else {
        rsa = s->session->cert->rsa_tmp;
        dh = s->session->cert->dh_tmp;
    }

    /* This is the passed certificate */

    idx = c->cert_type;
    sig_type = SSLCERT_get_signature_type(c->pkeys[idx].x509);
    pkey = SSLCERT_get_pubkey(c->pkeys[idx].x509);
    i = SSL_X509_certificate_type_ex(sig_type, pkey);

    /* Check that we have a certificate if we require one */
    if ((algs & SSL_aRSA) && !has_bits(i, EVP_PK_RSA | EVP_PKT_SIGN)) {
#line 1731 /* the line number is part of the binary */
        SSLerr(SSL_F_SSL3_CHECK_CERT_AND_ALGORITHM, 170);
        goto f_err;
    }
#ifndef NO_DSA
    else if ((algs & SSL_aDSS) && !has_bits(i, EVP_PK_DSA | EVP_PKT_SIGN)) {
        SSLerr(SSL_F_SSL3_CHECK_CERT_AND_ALGORITHM, 165);
        goto f_err;
    }
#endif

    if ((algs & SSL_kRSA) && !(has_bits(i, EVP_PK_RSA | EVP_PKT_ENC) || (rsa != NULL))) {
        SSLerr(SSL_F_SSL3_CHECK_CERT_AND_ALGORITHM, 169);
        goto f_err;
    }
#ifndef NO_DH
    else if ((algs & SSL_kEDH) && !(has_bits(i, EVP_PK_DH | EVP_PKT_EXCH) || (dh != NULL))) {
        SSLerr(SSL_F_SSL3_CHECK_CERT_AND_ALGORITHM, 163);
        goto f_err;
    } else if ((algs & SSL_kDHr) && !has_bits(i, EVP_PK_DH | EVP_PKS_RSA)) {
        SSLerr(SSL_F_SSL3_CHECK_CERT_AND_ALGORITHM, 164);
        goto f_err;
    }
#ifndef NO_DSA
    else if ((algs & SSL_kDHd) && !has_bits(i, EVP_PK_DH | EVP_PKS_DSA)) {
        SSLerr(SSL_F_SSL3_CHECK_CERT_AND_ALGORITHM, 162);
        goto f_err;
    }
#endif
#endif

    if ((algs & SSL_EXP) && !has_bits(i, EVP_PKT_EXP)) {
#ifndef NO_RSA
        if (algs & SSL_kRSA) {
            if ((rsa == NULL) || (RSA_size(rsa) > (unsigned int)(alg2 & 0xff00))) {
#line 1777 /* the line number is part of the binary */
                SSLerr(SSL_F_SSL3_CHECK_CERT_AND_ALGORITHM, 167);
                goto f_err;
            }
        } else
#endif
#ifndef NO_DH
            if (algs & (SSL_kEDH | SSL_kDHr | SSL_kDHd)) {
            if ((dh == NULL) || (DH_size(dh) > (unsigned int)(alg2 & 0xff00))) {
#line 1789 /* the line number is part of the binary */
                SSLerr(SSL_F_SSL3_CHECK_CERT_AND_ALGORITHM, 166);
                goto f_err;
            }
        } else
#endif
        {
            SSLerr(SSL_F_SSL3_CHECK_CERT_AND_ALGORITHM, 250);
            goto f_err;
        }
    }
    return (1);
f_err:
    ssl3_send_alert(s, SSL3_AL_FATAL, SSL_AD_HANDSHAKE_FAILURE);
err:
    return (0);
}
