// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BA5AC0.c */
/* netdnas: squares a big number, with fixed scratch space for four and eight words. Adapted from OpenSSL 0.9.4,
   crypto/bn/bn_sqr.c (BN_sqr). licence: ssleay (see THIRD_PARTY.md) */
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

/* the shared donor headers' names for what this file uses; a comment gives the likely name */
#define func_00BA46D0 func_006D5068 /* BN_copy */
#define func_00BA45C8 func_006D4F60 /* bn_expand2 */

#include "http/bignum.h"

extern void func_006D65E8(unsigned long *out, unsigned long *in, int words,
                          unsigned long *temporary); /* bn_sqr_normal */

/* likely: BN_sqr (high; same instructions as nethttp's BN_sqr; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00BA5AC0.c func_00BA5AC0
int func_006D6458(BIGNUM *result, BIGNUM *a, BN_CTX *ctx) {
    BIGNUM *temporary = &ctx->bn[ctx->tos];
    BIGNUM *work;
    int aWords, words;
    if (a == result) {
        work = &ctx->bn[ctx->tos + 1];
    } else {
        work = result;
    }
    aWords = a->top;
    if (aWords <= 0) {
        result->top = 0;
        return 1;
    }
    words = aWords * 2;
    if (!bn_wexpand(work, words)) {
        return 0;
    }
    work->top = words;
    work->neg = 0;
    if (aWords == 4) {
        unsigned long buffer[8];
        func_006D65E8(work->d, a->d, 4, buffer);
    } else if (aWords == 8) {
        unsigned long buffer[16];
        func_006D65E8(work->d, a->d, 8, buffer);
    } else {
        if (!bn_wexpand(temporary, words)) {
            return 0;
        }
        func_006D65E8(work->d, a->d, aWords, temporary->d);
    }
    if (words > 0 && !work->d[words - 1]) {
        work->top--;
    }
    if (work != result) {
        func_006D5068(result, work);
    }
    return 1;
}
