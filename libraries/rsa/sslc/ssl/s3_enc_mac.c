// cc: ee-gcc2.9-991111+as210 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > ssl > s3_enc_mac.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_enc.c).
   SSL 3's key block derivation, handshake hash and record MAC. */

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
#define RCOM_HCTX(h)    ((EVP_MD_CTX *)(h))

extern unsigned char ssl3_pad_1[48];

extern unsigned char ssl3_pad_2[48];

#ifndef NO_PROTO

int ssl3_handshake_mac(SSL *s, EVP_MD_CTX *in_ctx, unsigned char *sender, int len, unsigned char *p);

#else

int ssl3_handshake_mac();

#endif

/* SSL-C: same derivation as the stock one, with allocated EVP digest contexts. */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_enc.c ssl3_generate_key_block
void ssl3_generate_key_block(s, km, num) SSL *s;
unsigned char *km;
int num;
{
    EVP_MD_CTX *m5;
    EVP_MD_CTX *s1;
    unsigned char buf[16], smd[EVP_MAX_MD_SIZE];
    unsigned char c = 'A';
    unsigned int n;
    int i, j, k;
    int md5_len, sha1_len;

    m5 = EVP_MD_CTX_new();
    s1 = EVP_MD_CTX_new();
    EVP_DigestInit(m5, EVP_md5_digest());
    EVP_DigestInit(s1, EVP_sha1_digest());
    md5_len = EVP_MD_CTX_size(m5);
    sha1_len = EVP_MD_CTX_size(s1);

    k = 0;
    for (i = 0; i < num; i += md5_len) {
        k++;
        for (j = 0; j < k; j++) {
            buf[j] = c;
        }
        c++;
        EVP_DigestInit(s1, NULL);
        EVP_DigestUpdate(s1, buf, k);
        EVP_DigestUpdate(s1, s->session->master_key, s->session->master_key_length);
        EVP_DigestUpdate(s1, s->s3->server_random, SSL3_RANDOM_SIZE);
        EVP_DigestUpdate(s1, s->s3->client_random, SSL3_RANDOM_SIZE);
        EVP_DigestFinal(s1, smd, &n);

        EVP_DigestInit(m5, NULL);
        EVP_DigestUpdate(m5, s->session->master_key, s->session->master_key_length);
        EVP_DigestUpdate(m5, smd, sha1_len);
        if ((i + md5_len) > num) {
            EVP_DigestFinal(m5, smd, &n);
            memcpy(km, smd, (num - i));
        } else {
            EVP_DigestFinal(m5, km, &n);
        }

        km += md5_len;
    }
    memset(smd, 0, sha1_len);
    EVP_MD_CTX_free(m5);
    EVP_MD_CTX_free(s1);
}

#line 145 /* the line number is part of the binary */

/* SSL-C: no EVP_MD_CTX on the stack: the context is the SSL's md_ctx, copied with
 * EVP_MD_CTX_copy. */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_enc.c ssl3_handshake_mac
int ssl3_handshake_mac(s, in_ctx, sender, len, p)
SSL *s;
EVP_MD_CTX *in_ctx;
unsigned char *sender;
int len;
unsigned char *p;
{
    unsigned int ret;
    int npad, n;
    unsigned int i;
    unsigned char md_buf[EVP_MAX_MD_SIZE];

    if (!EVP_MD_CTX_copy(s->md_ctx, in_ctx)) {
        return (0);
    }

    n = EVP_MD_CTX_size(s->md_ctx);
    npad = (48 / n) * n;

    if (sender != NULL) {
        EVP_DigestUpdate(s->md_ctx, sender, len);
    }
    EVP_DigestUpdate(s->md_ctx, s->session->master_key, s->session->master_key_length);
    EVP_DigestUpdate(s->md_ctx, ssl3_pad_1, npad);
    EVP_DigestFinal(s->md_ctx, md_buf, &i);

    EVP_DigestInit(s->md_ctx, EVP_MD_CTX_digest(s->md_ctx));
    EVP_DigestUpdate(s->md_ctx, s->session->master_key, s->session->master_key_length);
    EVP_DigestUpdate(s->md_ctx, ssl3_pad_2, npad);
    EVP_DigestUpdate(s->md_ctx, md_buf, i);
    EVP_DigestFinal(s->md_ctx, p, &ret);

    return ((int)ret);
}

// src: OPENBN ref/sslc-2.1.0/ssl/s3_enc.c ssl3_mac
int ssl3_mac(ssl, md, send)
SSL *ssl;
unsigned char *md;
int send;
{
    SSL3_RECORD *rec;
    unsigned char *mac_sec, *seq;
    EVP_MD *hash;
    unsigned char *p, rec_char;
    unsigned int md_size;
    int npad, i;

    if (send) {
        rec = &(ssl->s3->wrec);
        mac_sec = &(ssl->s3->write_mac_secret[0]);
        seq = &(ssl->s3->write_sequence[0]);
        hash = ssl->write_hash;
        md_size = ssl->write_hash_size;
    } else {
        rec = &(ssl->s3->rrec);
        mac_sec = &(ssl->s3->read_mac_secret[0]);
        seq = &(ssl->s3->read_sequence[0]);
        hash = ssl->read_hash;
        md_size = ssl->read_hash_size;
    }

    npad = (48 / md_size) * md_size;

    /* Chop the digest off the end :-) */

    EVP_DigestInit(RCOM_HCTX(hash), NULL);
    EVP_DigestUpdate(RCOM_HCTX(hash), mac_sec, md_size);
    EVP_DigestUpdate(RCOM_HCTX(hash), ssl3_pad_1, npad);
    EVP_DigestUpdate(RCOM_HCTX(hash), seq, 8);
    rec_char = rec->type;
    EVP_DigestUpdate(RCOM_HCTX(hash), &rec_char, 1);
    p = md;
    s2n(rec->length, p);
    EVP_DigestUpdate(RCOM_HCTX(hash), md, 2);
    EVP_DigestUpdate(RCOM_HCTX(hash), rec->input, rec->length);
    EVP_DigestFinal(RCOM_HCTX(hash), md, NULL);

    EVP_DigestInit(RCOM_HCTX(hash), NULL);
    EVP_DigestUpdate(RCOM_HCTX(hash), mac_sec, md_size);
    EVP_DigestUpdate(RCOM_HCTX(hash), ssl3_pad_2, npad);
    EVP_DigestUpdate(RCOM_HCTX(hash), md, md_size);
    EVP_DigestFinal(RCOM_HCTX(hash), md, &md_size);

    for (i = 7; i >= 0; i--) {
        if (++seq[i]) {
            break;
        }
    }

    return (md_size);
}

#ifdef VERSION_F2
unsigned int __tbl_ssl3_pad_1_f2_0[12] __asm__("ssl3_pad_1") __attribute__((section(".data.ssl3_pad_1"))) = {
    0x36363636U, 0x36363636U, 0x36363636U, 0x36363636U, 0x36363636U, 0x36363636U,
    0x36363636U, 0x36363636U, 0x36363636U, 0x36363636U, 0x36363636U, 0x36363636U,
};
unsigned int __tbl_ssl3_pad_2_f2_1[12] __asm__("ssl3_pad_2") __attribute__((section(".data.ssl3_pad_2"))) = {
    0x5C5C5C5CU, 0x5C5C5C5CU, 0x5C5C5C5CU, 0x5C5C5C5CU, 0x5C5C5C5CU, 0x5C5C5C5CU,
    0x5C5C5C5CU, 0x5C5C5C5CU, 0x5C5C5C5CU, 0x5C5C5C5CU, 0x5C5C5C5CU, 0x5C5C5C5CU,
};
#else
unsigned int __tbl_ssl3_pad_1_f1_0[12] __asm__("ssl3_pad_1") __attribute__((section(".data.ssl3_pad_1"))) = {
    0x36363636U, 0x36363636U, 0x36363636U, 0x36363636U, 0x36363636U, 0x36363636U,
    0x36363636U, 0x36363636U, 0x36363636U, 0x36363636U, 0x36363636U, 0x36363636U,
};
unsigned int __tbl_ssl3_pad_2_f1_1[12] __asm__("ssl3_pad_2") __attribute__((section(".data.ssl3_pad_2"))) = {
    0x5C5C5C5CU, 0x5C5C5C5CU, 0x5C5C5C5CU, 0x5C5C5C5CU, 0x5C5C5C5CU, 0x5C5C5C5CU,
    0x5C5C5C5CU, 0x5C5C5C5CU, 0x5C5C5C5CU, 0x5C5C5C5CU, 0x5C5C5C5CU, 0x5C5C5C5CU,
};
#endif
