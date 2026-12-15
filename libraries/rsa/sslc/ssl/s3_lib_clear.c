// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > s3_lib_clear.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_lib.c).
   ssl3_clear: resets SSL 3 connection state, keeping its buffers and handshake digests. */

/* ssl/s3_lib.c */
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
#define ssl3_cleanup_tmp ssl3_tmp_free
#include <stdio.h>
#include "nethttp/sslc-2.1.0/crypto/objects/objects.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#ifndef NOPROTO

void ssl3_cleanup_tmp(SSL *s);

#else

void ssl3_cleanup_tmp();

#endif
#line 467 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s3_lib.c ssl3_clear
#line 516

void ssl3_clear(s) SSL *s;
{
    unsigned char *rp, *wp;
    EVP_MD_CTX *dgst1, *dgst2;
    int wlen, rlen;

    rp = s->s3->rbuf.buf;
    wp = s->s3->wbuf.buf;
    rlen = s->s3->rbuf.alloc_size;
    wlen = s->s3->wbuf.alloc_size;
    dgst1 = s->s3->finish_dgst1;
    dgst2 = s->s3->finish_dgst2;

    if (s->s3->rrec.comp != NULL) {
        Free(s->s3->rrec.comp);
        s->s3->rrec.comp = NULL;
    }
    ssl3_cleanup_tmp(s);

    memset(s->s3, 0, sizeof(SSL3_CTX));
    s->s3->rbuf.alloc_size = rlen;
    s->s3->wbuf.alloc_size = wlen;
    s->s3->rbuf.buf = rp;
    s->s3->wbuf.buf = wp;
    s->s3->finish_dgst1 = dgst1;
    s->s3->finish_dgst2 = dgst2;
    if (s->s3->rbuf.buf != NULL) {
        memset(s->s3->rbuf.buf, 0, s->s3->rbuf.alloc_size);
    }
    ssl_free_wbio_buffer(s);
    s->packet_length = 0;
    s->s3->renegotiate = 0;
    s->s3->total_renegotiations = 0;
    s->s3->num_renegotiations = 0;
    s->s3->in_read_app_data = 0;
    s->version = SSL3_VERSION;
    s->s3->rrec.length = 0;
    s->s3->rrec.off = 0;
}

void ssl3_cleanup_tmp();

#line 683 /* the line number is part of the binary */
#line 729 /* the line number is part of the binary */
