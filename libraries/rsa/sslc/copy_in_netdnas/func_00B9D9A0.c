// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00B9D9A0.c */
/* netdnas: hashes the DER encoding of an object with the given digest. PAL ASN1_digest, adapted from SSLeay 0.9.1b,
   crypto/asn1/a_digest.c. See THIRD_PARTY.md. */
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
#define func_00BB1E68 func_006E2330 /* EVP_DigestInit */
#define func_00BB1F80 func_006E2448 /* EVP_DigestFinal */
#define func_00BB4858 func_006E4D20 /* EVP_MD_CTX_new */
#define func_00BB48D0 func_006E4D98 /* EVP_MD_CTX_free */
#define func_00BC0A38 func_006F09F0 /* R_malloc */
#define func_00BC0A88 func_006F0A40 /* R_free */

#include "http/hmac_state.h"

/* likely: ASN1_digest (high; same instructions as nethttp's ASN1_digest; name held: already a symbol of the game) */
// src: PES6 src/overlays/https/func_00B9D9A0.c func_00B9D9A0
int func_006CE510(int (*encode)(char *, unsigned char **), const EVP_MD *method, char *data, unsigned char *digest,
                  unsigned int *digestLength) {
    RcomEvpDigest *ctx;
    unsigned char *encoded = 0, *cursor;
    int length;
    int ok = 0;

    ctx = func_006E4D20();
    if (!ctx) {
        goto done;
    }
    length = encode(data, 0);
    if (length > 0) {
        encoded = func_006F09F0(length);
        if (!encoded) {
            goto done;
        }
    }
    cursor = encoded;
    encode(data, &cursor);
    if (!func_006E2330(ctx, method)) {
        goto done;
    }
    func_006E2418(ctx, encoded, length);
    func_006E2448(ctx, digest, digestLength);
    ok = 1;

done:
    if (encoded) {
        func_006F0A40(encoded);
    }
    if (ctx) {
        func_006E4D98(ctx);
    }
    return ok;
}
