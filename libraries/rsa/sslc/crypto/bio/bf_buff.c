// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > crypto > bio > bf_buff.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (bf_buff.c).
   The buffering BIO filter: its method and constructor, with a 1024 byte buffer each way. */

/* crypto/bio/bf_buff.c */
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

/* the donor headers' and sources' names for these */
#define methods_buffer D_00715378
#include <stdio.h>
#include <errno.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bio/bio.h"
#include "ssl/crypto/evp/evp_2.h"
#ifndef NOPROTO

int buffer_new(BIO *h);

#else

int buffer_new();

#endif
#define DEFAULT_BUFFER_SIZE 1024

extern BIO_METHOD methods_buffer;

#ifndef VERSION_F2
extern unsigned char D_0071B3C8[];
#endif
int buffer_free();
int buffer_gets();
int buffer_puts();
int buffer_read();
int buffer_write();
long buffer_ctrl();
#ifdef VERSION_F2
extern unsigned char D_0071B3C8[];
#endif

BIO_METHOD D_00715378 = {
    521, (char *)D_0071B3C8, buffer_write, buffer_read, buffer_puts, buffer_gets, buffer_ctrl, buffer_new,
    buffer_free,
};

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bf_buff.c BIO_f_buffer
BIO_METHOD *BIO_f_buffer() {
    return (&methods_buffer);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bf_buff.c buffer_new
int buffer_new(bi)
BIO *bi;
{
    BIO_F_BUFFER_CTX *ctx;

    ctx = (BIO_F_BUFFER_CTX *)Malloc(sizeof(BIO_F_BUFFER_CTX));
    if (ctx == NULL) {
        return (0);
    }
    ctx->ibuf = (char *)Malloc(DEFAULT_BUFFER_SIZE);
    if (ctx->ibuf == NULL) {
        Free(ctx);
        return (0);
    }
    ctx->obuf = (char *)Malloc(DEFAULT_BUFFER_SIZE);
    if (ctx->obuf == NULL) {
        Free(ctx->ibuf);
        Free(ctx);
        return (0);
    }
    ctx->ibuf_size = DEFAULT_BUFFER_SIZE;
    ctx->obuf_size = DEFAULT_BUFFER_SIZE;
    ctx->ibuf_len = 0;
    ctx->ibuf_off = 0;
    ctx->obuf_len = 0;
    ctx->obuf_off = 0;

    bi->init = 1;
    bi->ptr = (char *)ctx;
    bi->flags = 0;
    return (1);
}
