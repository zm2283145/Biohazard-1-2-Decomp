// cc: ee-gcc2.9-991111+as210 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > s3_enc_cipher_state.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_enc.c).
   ssl3_change_cipher_state: takes the new keys, MAC secret and IV for one direction from the key block (deriving the
   export versions with MD5) and starts that cipher. */

/* ssl/s3_enc.c */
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
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#ifndef NO_PROTO
#else
#endif
#line 145 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s3_enc.c ssl3_change_cipher_state
#line 146

int ssl3_change_cipher_state(s, which)
SSL *s;
int which;
{
    struct ssl_rw_st *rw;
    unsigned char *p, *key_block, *mac_secret;
    unsigned char exp_key[RCOM_MAX_KEY_LENGTH];
    unsigned char exp_iv[RCOM_MAX_KEY_LENGTH];
    unsigned char *ms, *key, *iv, *er1, *er2;
    EVP_CIPHER_CTX *dd;
    EVP_CIPHER *c;
    EVP_MD *m;
    int exp, n, i, j, k;
    EVP_MD_CTX *md;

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
    if ((rw->hash == NULL) && ((rw->hash = (EVP_MD *)EVP_MD_CTX_new()) == NULL)) {
        goto err;
    }
    s->hash_free = EVP_MD_CTX_free;
    if (!EVP_DigestInit((EVP_MD_CTX *)rw->hash, m)) {
        goto err;
    }
    rw->mac_size = EVP_MD_size(m);
    dd = rw->enc_ctx;
    if (!EVP_CIPHER_CTX_init(dd)) {
        goto err;
    }

    p = s->s3->tmp.key_block;
    i = EVP_MD_size(m);
    if (exp) {
        j = s->s3->tmp.new_cipher->algorithm2 & 0xff;
    } else {
        j = EVP_CIPHER_key_length(c);
    }
    k = EVP_CIPHER_iv_length(c);
    if ((which == SSL3_CHANGE_CIPHER_CLIENT_WRITE) || (which == SSL3_CHANGE_CIPHER_SERVER_READ)) {
        ms = &(p[0]);
        n = i + i;
        key = &(p[n]);
        n += j + j;
        iv = &(p[n]);
        n += k + k;
        er1 = &(s->s3->client_random[0]);
        er2 = &(s->s3->server_random[0]);
    } else {
        n = i;
        ms = &(p[n]);
        n += i + j;
        key = &(p[n]);
        n += j + k;
        iv = &(p[n]);
        n += k;
        er1 = &(s->s3->server_random[0]);
        er2 = &(s->s3->client_random[0]);
    }

    if (n > s->s3->tmp.key_block_length) {
        SSLerr(SSL_F_SSL3_CHANGE_CIPHER_STATE, 157);
        goto err2;
    }

    memcpy(mac_secret, ms, i);
    if (exp) {
        /* In here I set both the read and write key/iv to the
         * same value since only the correct one will be used :-).
         *
         * SSL-C: an allocated EVP_MD_CTX; the second EVP_DigestInit passes NULL
         * and keeps the digest set by the first. */

        md = EVP_MD_CTX_new();
        EVP_DigestInit(md, EVP_md5_digest());
        EVP_DigestUpdate(md, key, j);
        EVP_DigestUpdate(md, er1, SSL3_RANDOM_SIZE);
        EVP_DigestUpdate(md, er2, SSL3_RANDOM_SIZE);
        EVP_DigestFinal(md, &(exp_key[0]), NULL);
        key = &(exp_key[0]);

        if (k > 0) {
            EVP_DigestInit(md, NULL);
            EVP_DigestUpdate(md, er1, SSL3_RANDOM_SIZE);
            EVP_DigestUpdate(md, er2, SSL3_RANDOM_SIZE);
            EVP_DigestFinal(md, &(exp_iv[0]), NULL);
            iv = &(exp_iv[0]);
        }
        EVP_MD_CTX_free(md);
    }

    s->session->key_arg_length = 0;

    if (!EVP_CipherInit(dd, c, key, iv, (which & SSL3_CC_WRITE))) {
        goto err2;
    }

    memset(&(exp_key[0]), 0, sizeof(exp_key));
    memset(&(exp_iv[0]), 0, sizeof(exp_iv));
    return (1);
err:
    SSLerr(SSL_F_SSL3_CHANGE_CIPHER_STATE, ERR_R_MALLOC_FAILURE);
err2:
    return (0);
}
