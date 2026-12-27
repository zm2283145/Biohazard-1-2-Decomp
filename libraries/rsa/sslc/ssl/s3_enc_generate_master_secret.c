// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > s3_enc_generate_master_secret.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_enc.c).
   ssl3_generate_master_secret: SSL 3's three rounds of SHA-1 inside MD5 over the premaster secret and both randoms. */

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

/* the salts: a static of ssl3_generate_master_secret in the donor */
char D_0071D9E0[8] __attribute__((aligned(16))) = "CCC";

char D_0071D9E8[8] = "BB";

char D_0071D9F0[8] = "A";

unsigned char *D_00718C20[3] = {
    (unsigned char *)D_0071D9F0, (unsigned char *)D_0071D9E8, (unsigned char *)D_0071D9E0,
};

// src: OPENBN ref/sslc-2.1.0/ssl/s3_enc.c ssl3_generate_master_secret
int ssl3_generate_master_secret(s, out, p, len)
SSL *s;
unsigned char *out;
unsigned char *p;
int len;
{
    unsigned char buf[EVP_MAX_MD_SIZE];
    int i, ret = 0;
    unsigned int n;

    for (i = 0; i < 3; i++) {
        if (!EVP_DigestInit(s->md_ctx, s->ctx->sha1)) {
            return (0);
        }
        EVP_DigestUpdate(s->md_ctx, D_00718C20[i], strlen((char *)D_00718C20[i]));
        EVP_DigestUpdate(s->md_ctx, p, len);
        EVP_DigestUpdate(s->md_ctx, &(s->s3->client_random[0]), SSL3_RANDOM_SIZE);
        EVP_DigestUpdate(s->md_ctx, &(s->s3->server_random[0]), SSL3_RANDOM_SIZE);
        EVP_DigestFinal(s->md_ctx, buf, &n);

        if (!EVP_DigestInit(s->md_ctx, s->ctx->md5)) {
            return (0);
        }
        EVP_DigestUpdate(s->md_ctx, p, len);
        EVP_DigestUpdate(s->md_ctx, buf, n);
        EVP_DigestFinal(s->md_ctx, out, &n);
        out += n;
        ret += n;
    }
    return (ret);
}
