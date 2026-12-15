// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > t1_enc_setup_key_block.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (t1_enc.c).
   TLS 1's key block setup and record MAC. */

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

int tls1_generate_key_block();

// src: OPENBN ref/sslc-2.1.0/ssl/t1_enc.c tls1_setup_key_block
#line 332

/* @bug: when the second allocation or the generation fails, the buffers already allocated are leaked. SSLeay does
   the same. */
int tls1_setup_key_block(s)
SSL *s;
{
    unsigned char *p1, *p2;
    EVP_CIPHER *c;
    EVP_MD *hash;
    int num, exp;

    if (s->s3->tmp.key_block_length != 0) {
        return (1);
    }

    if (!ssl_cipher_get_evp(s->session->cipher, &c, &hash)) {
        SSLerr(212, SSL_R_CIPHER_OR_HASH_UNAVAILABLE);
        return (0);
    }

    s->s3->tmp.new_sym_enc = c;
    s->s3->tmp.new_hash = hash;

    exp = (s->session->cipher->algorithms & SSL_EXPORT) ? 1 : 0;

    num = EVP_CIPHER_key_length(c) + EVP_MD_size(hash) + EVP_CIPHER_iv_length(c);
    num *= 2;
    num++;

    ssl3_cleanup_key_block(s);

    if ((p1 = (unsigned char *)Malloc(num)) == NULL) {
        goto err;
    }
    if ((p2 = (unsigned char *)Malloc(num)) == NULL) {
        goto err;
    }

    s->s3->tmp.key_block_length = num;
    s->s3->tmp.key_block = p1;

#ifdef TLS_DEBUG
    printf("client random\n");
    {
        int z;
        for (z = 0; z < SSL3_RANDOM_SIZE; z++) {
            printf("%02X%c", s->s3->client_random[z], ((z + 1) % 16) ? ' ' : '\n');
        }
    }
    printf("server random\n");
    {
        int z;
        for (z = 0; z < SSL3_RANDOM_SIZE; z++) {
            printf("%02X%c", s->s3->server_random[z], ((z + 1) % 16) ? ' ' : '\n');
        }
    }
    printf("pre-master\n");
    {
        int z;
        for (z = 0; z < s->session->master_key_length; z++) {
            printf("%02X%c", s->session->master_key[z], ((z + 1) % 16) ? ' ' : '\n');
        }
    }
#endif
    if (!tls1_generate_key_block(s, p1, p2, num)) {
        goto err2;
    }
    memset(p2, 0, num);
    Free(p2);
#ifdef TLS_DEBUG
    printf("\nkey block\n");
    {
        int z;
        for (z = 0; z < num; z++) {
            printf("%02X%c", p1[z], ((z + 1) % 16) ? ' ' : '\n');
        }
    }
#endif

    return (1);
err:

    SSLerr(212, ERR_R_MALLOC_FAILURE);
err2:
    return (0);
}

// src: OPENBN ref/sslc-2.1.0/ssl/t1_enc.c tls1_mac
int tls1_mac(ssl, md, send)
SSL *ssl;
unsigned char *md;
int send;
{
    SSL3_RECORD *rec;
    unsigned char *mac_sec, *seq;
    unsigned int md_size;
    int i;
    HMAC_CTX *hash;
    EVP_MD *m;
    unsigned char buf[5];

    if (send) {
        rec = &(ssl->s3->wrec);
        mac_sec = &(ssl->s3->write_mac_secret[0]);
        seq = &(ssl->s3->write_sequence[0]);
        hash = (HMAC_CTX *)ssl->write_hash;
    } else {
        rec = &(ssl->s3->rrec);
        mac_sec = &(ssl->s3->read_mac_secret[0]);
        seq = &(ssl->s3->read_sequence[0]);
        hash = (HMAC_CTX *)ssl->read_hash;
    }

    m = HMAC_digest(hash);
    md_size = EVP_MD_size(m);

    buf[0] = rec->type;
    buf[1] = TLS1_VERSION_MAJOR;
    buf[2] = TLS1_VERSION_MINOR;
    buf[3] = rec->length >> 8;
    buf[4] = rec->length & 0xff;

    /* I should fix this up TLS TLS TLS TLS TLS XXXXXXXX */
    if (!HMAC_Init(hash, mac_sec, md_size, NULL)) {
        return (0);
    }
    HMAC_Update(hash, seq, 8);
    HMAC_Update(hash, buf, 5);
    HMAC_Update(hash, rec->input, rec->length);
    if (!HMAC_Final(hash, md, &md_size)) {
        return (0);
    }

#ifdef TLS_DEBUG
    printf("sec=");
    {
        int z;
        for (z = 0; z < md_size; z++) {
            printf("%02X ", mac_sec[z]);
        }
        printf("\n");
    }
    printf("seq=");
    {
        int z;
        for (z = 0; z < 8; z++) {
            printf("%02X ", seq[z]);
        }
        printf("\n");
    }
    printf("buf=");
    {
        int z;
        for (z = 0; z < 5; z++) {
            printf("%02X ", buf[z]);
        }
        printf("\n");
    }
    printf("rec=");
    {
        int z;
        for (z = 0; z < rec->length; z++) {
            printf("%02X ", buf[z]);
        }
        printf("\n");
    }
#endif

    for (i = 7; i >= 0; i--) {
        if (++seq[i]) {
            break;
        }
    }

#ifdef TLS_DEBUG
    {
        int z;
        for (z = 0; z < md_size; z++) {
            printf("%02X ", md[z]);
        }
        printf("\n");
    }
#endif
    return (md_size);
}
