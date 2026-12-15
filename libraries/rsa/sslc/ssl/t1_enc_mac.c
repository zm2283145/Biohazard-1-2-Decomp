// cc: ee-gcc2.9-991111+as210 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > t1_enc_mac.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (t1_enc.c).
   tls1_final_finish_mac: the 12-byte FINISHED value from both handshake digests. */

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

// src: OPENBN ref/sslc-2.1.0/ssl/t1_enc.c tls1_final_finish_mac
int tls1_final_finish_mac(s, in1_ctx, in2_ctx, str, slen, out)
SSL *s;
EVP_MD_CTX *in1_ctx, *in2_ctx;
unsigned char *str;
int slen;
unsigned char *out;
{
    unsigned int i;
    unsigned char buf[TLS_MD_MAX_CONST_SIZE + MD5_DIGEST_LENGTH + SHA_DIGEST_LENGTH];
    unsigned char *q, buf2[12];

    q = buf;
    memcpy(q, str, slen);
    q += slen;

    if (!EVP_MD_CTX_copy(s->md_ctx, in1_ctx)) {
        return (0);
    }
    EVP_DigestFinal(s->md_ctx, q, &i);
    q += i;
    if (!EVP_MD_CTX_copy(s->md_ctx, in2_ctx)) {
        return (0);
    }
    EVP_DigestFinal(s->md_ctx, q, &i);
    q += i;

    if (!tls1_PRF(s->ctx->md5, s->ctx->sha1, buf, q - buf, s->session->master_key, s->session->master_key_length, out,
                  buf2, 12)) {
        return (0);
    }

    return ((int)12);
}
