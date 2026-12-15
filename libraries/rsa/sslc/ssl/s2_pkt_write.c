// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > s2_pkt_write.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s2_pkt.c).
   ssl2_write: sends application data as SSL 2 records, finishing the handshake first when needed. */

/* ssl/s2_pkt.c */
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
#include <errno.h>
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#ifndef NOPROTO

int do_ssl_write(SSL *s, char *buf, unsigned int len);

#else

int do_ssl_write();

#endif
#line 234 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s2_pkt.c ssl2_write
#line 338

int ssl2_write(s, buf, len)
SSL *s;
char *buf;
int len;
{
    unsigned int n, tot;
    int i;
    void (*cb)() = NULL;
    void *cbarg = NULL;

    if (SSL_state(s) & SSL_ST_INIT) {
        if (!s->in_handshake) {
            if (s->handshake_func == NULL) {
#line 352 /* the line number is part of the binary */
                SSLerr(127, 1101);
                return (-1);
            }
            i = s->handshake_func(s);
            if (i < 0) {
                return (i);
            }
            if (i == 0) {
                SSLerr(127, 229);
                return (-1);
            }
        }
    }

    if (s->error) {
        ssl2_write_error(s);
        if (s->error) {
            return (-1);
        }
    }

    clear_sys_error();
    s->rwstate = SSL_NOTHING;
    if (len <= 0) {
        return (len);
    }

    tot = s->s2->wnum;
    s->s2->wnum = 0;

    n = (len - tot);
    for (;;) /* match: a loop, which the compiler aligns */
    {
        i = do_ssl_write(s, &(buf[tot]), n);
        if (!s->in_handshake) {
            if (s->app_data_cb != NULL) {
                cb = s->app_data_cb;
                cbarg = s->app_data_cb_arg;
            } else if (s->ctx->ctx_app_data_cb != NULL) {
                cb = s->ctx->ctx_app_data_cb;
                cbarg = s->ctx->ctx_app_data_cb_arg;
            }
            if (cb != NULL) {
                cb(s, 8, cbarg);
            }
        }
        if (i <= 0) {
            s->s2->wnum = tot;
            return (i);
        }
        if (i == (int)n) {
            return (tot + i);
        }

        n -= i;
        tot += i;
    }
}

#line 410 /* the line number is part of the binary */

int do_ssl_write();

#line 589 /* the line number is part of the binary */
