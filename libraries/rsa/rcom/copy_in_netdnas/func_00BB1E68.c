// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BB1E68.c */
/* netdnas: starts a digest: takes the method (or keeps the last), gives it a state block of its size and runs its
   optional preparation and its init. */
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
#define func_001C48E8 memset
#define func_00BB3380 func_006E3848 /* ERR_put_error */
#define func_00BC0A38 func_006F09F0 /* R_malloc */
#define func_00BC0A88 func_006F0A40 /* R_free */

#include "http/hmac_state.h"

/* a digest method with the extra preparation call this library adds */
typedef struct {
    EVP_MD digest;
    void (*prepare)(void *state, const void *parameter);
    const void *parameter;
} RcomDigestMethod;

/* likely: EVP_DigestInit (high; same instructions as nethttp's EVP_DigestInit; name held: already a symbol of the
   game) */
// src: PES6 src/overlays/https/func_00BB1E68.c func_00BB1E68
s32 func_006E2330(RcomEvpDigest *ctx, const EVP_MD *method) {
    const RcomDigestMethod *extended;
    if (!method) {
        method = ctx->method;
    } else {
        ctx->method = method;
    }
    if (!method) {
        func_006E3848(6, 113, 117, 0, 0);
        return 0;
    }
    if (!ctx->state || (s32)ctx->stateSize < method->ctx_size) {
        if (ctx->state) {
            func_006F0A40(ctx->state);
        }
        ctx->state = func_006F09F0(method->ctx_size);
        if (!ctx->state) {
            func_006E3848(6, 113, 33, 0, 0);
            return 0;
        }
        memset(ctx->state, 0, method->ctx_size);
    }
    ctx->stateSize = method->ctx_size;
    extended = (const RcomDigestMethod *)method;
    if (extended->prepare) {
        extended->prepare(ctx->state, extended->parameter);
    }
    method->init(ctx->state);
    return 1;
}
