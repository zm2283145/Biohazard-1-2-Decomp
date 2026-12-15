// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00B9D700.c */
/* netdnas: reads one DER object from a BIO into a growing buffer, then hands the bytes to the given decoder. PAL
   ASN1_d2i_bio, adapted from SSLeay 0.9.1b, crypto/asn1/a_d2i_fp.c. See THIRD_PARTY.md. */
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

#include "ssl/netdnas_sslc.h"

extern BUF_MEM *func_006DA9F8(void);                       /* BUF_MEM_new */
extern void func_006DAA50(BUF_MEM *buffer);                 /* BUF_MEM_free */
extern int func_006DAAA8(BUF_MEM *buffer, int length);      /* BUF_MEM_grow */
extern int func_006D3598(BIO *in, char *data, int length);  /* BIO_read */
extern void func_006E3A00(void);                            /* ERR_clear_error */
extern unsigned long func_006E3A58(void);                   /* ERR_peek_error */
extern unsigned long func_006E3A28(void);                   /* ERR_get_error */

/* likely: ASN1_d2i_bio (high; same instructions as nethttp's ASN1_d2i_bio; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00B9D700.c func_00B9D700
char *func_006CE270(char *(*create)(void), char *(*decode)(unsigned char **, unsigned char **, long), BIO *input,
                    unsigned char **out) {
    BUF_MEM *buffer;
    unsigned char *p;
    int n;
    char *result = 0;
    ASN1_CTX c;
    int want = 8;
    int depth = 0;
    int offset = 0;
    int length = 0;

    (void)create;
    buffer = func_006DA9F8();
    if (!buffer) {
        func_006E3848(13, 104, 33, 0, 0);
        return 0;
    }
    func_006E3A00();
    for (;;) {
        if (want >= length - offset) {
            want -= length - offset;
            if (!func_006DAAA8(buffer, length + want)) {
                func_006E3848(13, 104, 33, 0, 0);
                goto done;
            }
            n = func_006D3598(input, buffer->data + length, want);
            if (n < 0 && length - offset == 0) {
                func_006E3848(13, 104, 128, 0, 0);
                goto done;
            }
            if (n > 0) {
                length += n;
            }
        }
        p = (unsigned char *)buffer->data + offset;
        c.p = p;
        c.inf = func_006CF948(&c.p, &c.slen, &c.tag, &c.xclass, length - offset);
        if (c.inf & 0x80) {
            unsigned long reason = (int)(func_006E3A58() & 0xfff);
            if (reason != 137) {
                goto done;
            }
            func_006E3A28();
        }
        n = c.p - p;
        offset += n;
        if (c.inf & 1) {
            ++depth;
            want = 8;
        } else if (depth && c.slen == 0 && c.tag == 0) {
            --depth;
            if (depth <= 0) {
                break;
            }
            want = 8;
        } else {
            want = (int)c.slen;
            if (want > length - offset) {
                want -= length - offset;
                if (!func_006DAAA8(buffer, length + want)) {
                    func_006E3848(13, 104, 33, 0, 0);
                    goto done;
                }
                while (want > 0) {
                    n = func_006D3598(input, buffer->data + length, want);
                    if (n <= 0) {
                        func_006E3848(13, 104, 128, 0, 0);
                        goto done;
                    }
                    length += n;
                    want -= n;
                }
            }
            offset += (int)c.slen;
            if (depth <= 0) {
                break;
            }
            want = 8;
        }
    }
    p = (unsigned char *)buffer->data;
    result = decode(out, &p, offset);

done:
    if (buffer) {
        func_006DAA50(buffer);
    }
    return result;
}
