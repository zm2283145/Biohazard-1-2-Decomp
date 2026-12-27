// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > crypto > bio > bss_mem.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (bss_mem.c).
   The memory BIO: its method, reading bytes and lines out of the buffer, which move the rest down. */

/* crypto/bio/bss_mem.c */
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
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bio/bio.h"
#ifndef NOPROTO

int mem_read(BIO *h, char *buf, int size);

int mem_gets(BIO *h, char *str, int size);

#else

int mem_read();

int mem_gets();

#endif

int mem_free();
int mem_new();
int mem_puts();
int mem_write();
long mem_ctrl();

char D_0071BA40[16] = "memory buffer";

BIO_METHOD mem_method = {
    1025, (char *)D_0071BA40, mem_write, mem_read, mem_puts, mem_gets, mem_ctrl, mem_new, mem_free,
};

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bss_mem.c BIO_s_mem
BIO_METHOD *BIO_s_mem() {
    return (&mem_method);
}

/* SSL-C: a memory BIO, without arguments. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bss_mem.c BIO_new_mem
BIO *BIO_new_mem() {
    BIO *ret;

    if ((ret = BIO_new(BIO_s_mem())) == NULL) {
        return (NULL);
    }
    return (ret);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bss_mem.c mem_read
int mem_read(b, out, outl)
BIO *b;
char *out;
int outl;
{
    int ret = -1;
    BUF_MEM *bm;
    int i;
    char *from, *to;

    bm = (BUF_MEM *)b->ptr;
    BIO_clear_retry_flags(b);
    ret = (outl > bm->length) ? bm->length : outl;
    if ((out != NULL) && (ret > 0)) {
        memcpy(out, bm->data, ret);
        bm->length -= ret;
        /* memmove(&(bm->data[0]),&(bm->data[ret]), bm->length); */
        from = (char *)&(bm->data[ret]);
        to = (char *)&(bm->data[0]);
        for (i = 0; i < bm->length; i++) {
            to[i] = from[i];
        }
    } else if (bm->length == 0) {
        /* RCOM: EOF only when b->num (set via mem_ctrl case 130) is 0 */
        if (b->num != 0) {
            BIO_set_retry_read(b);
        }
        ret = b->num;
    }
    return (ret);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bss_mem.c mem_gets
int mem_gets(bp, buf, size)
BIO *bp;
char *buf;
int size;
{
    int i, j;
    int ret = -1;
    char *p;
    BUF_MEM *bm = (BUF_MEM *)bp->ptr;

    BIO_clear_retry_flags(bp);
    j = bm->length;
    if (j <= 0) {
        return (0);
    }
    p = bm->data;
    for (i = 0; i < j; i++) {
        if (p[i] == '\n') {
            break;
        }
    }
    if (i == j) {
        BIO_set_retry_read(bp);
        /* return(-1);  change the semantics 0.6.6a */
    } else {
        i++;
    }
    /* i is the max to copy */
    if ((size - 1) < i) {
        i = size - 1;
    }
    i = mem_read(bp, buf, i);
    if (i > 0) {
        buf[i] = '\0';
    }
    ret = i;
    return (ret);
}
