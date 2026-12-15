// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > t1_enc_change_cipher_state.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (t1_enc.c).
   tls1_change_cipher_state: takes the new keys, MAC secret and IV for one direction from the key block (deriving the
   export versions with the pseudo-random function) and starts that cipher. */

/* ssl/t1_enc.c */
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
#include "nethttp/sslc-2.1.0/crypto/evp/evp.h"
#include "nethttp/sslc-2.1.0/crypto/hmac/hmac.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"

int tls1_PRF();

// src: OPENBN ref/sslc-2.1.0/ssl/t1_enc.c tls1_change_cipher_state
#line 177

int tls1_change_cipher_state(s, which)
SSL *s;
int which;
{
    struct ssl_rw_st *rw;
    unsigned char *p, *key_block, *mac_secret;
    unsigned char *exp_label;
    unsigned char buf[RCOM_MAX_KEY_LENGTH + SSL3_RANDOM_SIZE * 2];
    unsigned char tmp1[RCOM_MAX_KEY_LENGTH];
    unsigned char tmp2[RCOM_MAX_KEY_LENGTH];
    unsigned char iv1[RCOM_MAX_KEY_LENGTH * 2];
    unsigned char iv2[RCOM_MAX_KEY_LENGTH * 2];
    unsigned char *ms, *key, *iv, *er1, *er2;
    int client_write;
    EVP_CIPHER_CTX *dd;
    EVP_CIPHER *c;
    EVP_MD *m;
    int exp, n, i, j, k, exp_label_len;

    exp = (s->s3->tmp.new_cipher->algorithms & SSL_EXPORT) ? 1 : 0;
    c = s->s3->tmp.new_sym_enc;
    m = s->s3->tmp.new_hash;
    key_block = s->s3->tmp.key_block;

    if (which & SSL3_CC_READ) {
        rw = (struct ssl_rw_st *)&(s->read_hash_size);
        memset(&(s->s3->read_sequence[0]), 0, 8);
        mac_secret = &(s->s3->read_mac_secret[0]);
    } else {
        rw = (struct ssl_rw_st *)&(s->write_hash_size);
        memset(&(s->s3->write_sequence[0]), 0, 8);
        mac_secret = &(s->s3->write_mac_secret[0]);
    }

    if ((rw->enc_ctx == NULL) && ((rw->enc_ctx = EVP_CIPHER_CTX_new()) == NULL)) {
        goto err;
    }
    if ((rw->hash == NULL) && ((rw->hash = (EVP_MD *)HMAC_new()) == NULL)) {
        goto err;
    }
    s->hash_free = HMAC_free;
    if (!HMAC_Init((HMAC_CTX *)rw->hash, NULL, 0, m)) {
        goto err;
    }
    rw->mac_size = EVP_MD_size(m);
    dd = rw->enc_ctx;
    if (!EVP_CIPHER_CTX_init(dd)) {
        goto err;
    }

    p = s->s3->tmp.key_block;
    i = EVP_MD_size(m);
    j = s->s3->tmp.new_cipher->algorithm2 & 0xff;
    if (!j) {
        j = EVP_CIPHER_key_length(c);
    }
    k = EVP_CIPHER_iv_length(c);
    er1 = &(s->s3->client_random[0]);
    er2 = &(s->s3->server_random[0]);
    if ((which == SSL3_CHANGE_CIPHER_CLIENT_WRITE) || (which == SSL3_CHANGE_CIPHER_SERVER_READ)) {
        ms = &(p[0]);
        n = i + i;
        key = &(p[n]);
        n += j + j;
        iv = &(p[n]);
        n += k + k;
        exp_label = (unsigned char *)TLS_MD_CLIENT_WRITE_KEY_CONST;
        exp_label_len = TLS_MD_CLIENT_WRITE_KEY_CONST_SIZE;
        client_write = 1;
    } else {
        n = i;
        ms = &(p[n]);
        n += i + j;
        key = &(p[n]);
        n += j + k;
        iv = &(p[n]);
        n += k;
        exp_label = (unsigned char *)TLS_MD_SERVER_WRITE_KEY_CONST;
        exp_label_len = TLS_MD_SERVER_WRITE_KEY_CONST_SIZE;
        client_write = 0;
    }

    if (n > s->s3->tmp.key_block_length) {
#line 257 /* the line number is part of the binary */
        SSLerr(210, 157);
        goto err2;
    }

    memcpy(mac_secret, ms, i);
#ifdef TLS_DEBUG
    printf("which = %04X\nmac key=", which);
    {
        int z;
        for (z = 0; z < i; z++) {
            printf("%02X%c", ms[z], ((z + 1) % 16) ? ' ' : '\n');
        }
    }
#endif
    if (exp) {
        /* In here I set both the read and write key/iv to the
         * same value since only the correct one will be used :-).
         */
        p = buf;
        memcpy(p, exp_label, exp_label_len);
        p += exp_label_len;
        memcpy(p, s->s3->client_random, SSL3_RANDOM_SIZE);
        p += SSL3_RANDOM_SIZE;
        memcpy(p, s->s3->server_random, SSL3_RANDOM_SIZE);
        p += SSL3_RANDOM_SIZE;
        if (!tls1_PRF(s->ctx->md5, s->ctx->sha1, buf, p - buf, key, j, tmp1, tmp2, EVP_CIPHER_key_length(c))) {
            goto err2;
        }
        key = tmp1;

        if (k > 0) {
            p = buf;
            memcpy(p, TLS_MD_IV_BLOCK_CONST, TLS_MD_IV_BLOCK_CONST_SIZE);
            p += TLS_MD_IV_BLOCK_CONST_SIZE;
            memcpy(p, s->s3->client_random, SSL3_RANDOM_SIZE);
            p += SSL3_RANDOM_SIZE;
            memcpy(p, s->s3->server_random, SSL3_RANDOM_SIZE);
            p += SSL3_RANDOM_SIZE;
            if (!tls1_PRF(s->ctx->md5, s->ctx->sha1, buf, p - buf, "", 0, iv1, iv2, k * 2)) {
                goto err2;
            }
            if (client_write) {
                iv = iv1;
            } else {
                iv = &(iv1[k]);
            }
        }
    }

    s->session->key_arg_length = 0;

    if (!EVP_CipherInit(dd, c, key, iv, (which & SSL3_CC_WRITE))) {
        goto err2;
    }
#ifdef TLS_DEBUG
    printf("which = %04X\nkey=", which);
    {
        int z;
        for (z = 0; z < EVP_CIPHER_key_length(c); z++) {
            printf("%02X%c", key[z], ((z + 1) % 16) ? ' ' : '\n');
        }
    }
    printf("\niv=");
    {
        int z;
        for (z = 0; z < k; z++) {
            printf("%02X%c", iv[z], ((z + 1) % 16) ? ' ' : '\n');
        }
    }
    printf("\n");
#endif

    memset(tmp1, 0, sizeof(tmp1));
    memset(tmp2, 0, sizeof(tmp2));
    memset(iv1, 0, sizeof(iv1));
    memset(iv2, 0, sizeof(iv2));
    return (1);
err:

    SSLerr(210, 33);
err2:
    return (0);
}
