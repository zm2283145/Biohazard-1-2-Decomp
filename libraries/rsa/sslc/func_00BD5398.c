// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BD5398.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   dsa_verify_cb: SSLeay's DSA_verify, installed as the library's DSA verification callback. */

/* PAL DSA_verify, adapted from SSLeay 0.9.1b, crypto/dsa/dsa_vrf.c. See THIRD_PARTY.md. */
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
#include "nethttp/sslc/err.h"
#include "http/bignum.h"
#include "http/montgomery_state.h"

typedef struct {
    unsigned char *p;
    int eos, error, inf, tag, xclass;
    long slen;
    unsigned char *max, *q, **pp;
    int line;
} ASN1_CTX;

extern BN_CTX *BN_CTX_new(void);

extern void BN_CTX_free(BN_CTX *ctx);

extern void BN_init(BIGNUM *number);

extern void BN_free(BIGNUM *number);

extern BIGNUM *BN_bin2bn(const unsigned char *bytes, int length, BIGNUM *out);

extern BIGNUM *BN_mod_inverse(BIGNUM *out, const BIGNUM *a, const BIGNUM *n, BN_CTX *ctx);

extern int BN_mod_mul(BIGNUM *out, const BIGNUM *a, const BIGNUM *b, const BIGNUM *n, BN_CTX *ctx);

extern int BN_mod_exp2_mont(BIGNUM *out, const BIGNUM *a, const BIGNUM *p, const BIGNUM *b, const BIGNUM *q,
                            const BIGNUM *m, BN_CTX *ctx, BN_MONT_CTX *mont);

extern int BN_mod(BIGNUM *out, const BIGNUM *a, const BIGNUM *n, BN_CTX *ctx);

extern int BN_ucmp(const BIGNUM *a, const BIGNUM *b);

extern BN_MONT_CTX *BN_MONT_CTX_new(void);

extern int BN_MONT_CTX_set_word(BN_MONT_CTX *mont, const BIGNUM *p, BN_CTX *ctx);

extern int asn1_GetSequence(ASN1_CTX *c, long *length);

extern int asn1_Finish(ASN1_CTX *c);

extern ASN1_STRING *d2i_ASN1_INTEGER(ASN1_STRING **out, unsigned char **in, long length);

extern void ASN1_STRING_free(ASN1_STRING *value);

/* @bug: c.error is never set, so the ASN.1 error path reports a reason from uninitialised stack. */
// src: PES6 src/overlays/https/func_00BD5398.c func_00BD5398
int dsa_verify_cb(int type, const unsigned char *digest, unsigned int digestLength, const unsigned char *signature,
                  unsigned int signatureLength, void *opaqueKey) {
    DSA *key = opaqueKey;
    long length = (int)signatureLength;
    ASN1_CTX c;
    BN_CTX *ctx;
    BIGNUM u1, u2, r, v;
    ASN1_STRING *integer = 0;
    BN_MONT_CTX *mont;
    int result = 0;

    (void)type;
    ctx = BN_CTX_new();
    if (!ctx) {
        goto asnError;
    }
    BN_init(&u1);
    BN_init(&u2);
    BN_init(&r);
    BN_init(&v);

    c.p = (unsigned char *)signature;
    c.max = length ? c.p + length : 0;
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 57;
        goto asnError;
    }
    c.q = c.p;
    if (!d2i_ASN1_INTEGER(&integer, &c.p, c.slen)) {
        c.line = 58;
        goto asnError;
    }
    c.slen -= c.p - c.q;
    if (!BN_bin2bn(integer->data, integer->length, &r)) {
        goto bnError;
    }
    c.q = c.p;
    if (!d2i_ASN1_INTEGER(&integer, &c.p, c.slen)) {
        c.line = 61;
        goto asnError;
    }
    c.slen -= c.p - c.q;
    if (!BN_bin2bn(integer->data, integer->length, &u1)) {
        goto bnError;
    }
    if (!asn1_Finish(&c)) {
        goto asnError;
    }
    if (!key->method_mont_p && (key->flags & 1)) {
        key->method_mont_p = (char *)BN_MONT_CTX_new();
        if (key->method_mont_p && !BN_MONT_CTX_set_word((BN_MONT_CTX *)key->method_mont_p, key->p, ctx)) {
            goto asnError;
        }
    }
    mont = (BN_MONT_CTX *)key->method_mont_p;
    if (!BN_mod_inverse(&u2, &u1, key->q, ctx)) {
        goto bnError;
    }
    if (!BN_bin2bn(digest, digestLength, &u1)) {
        goto bnError;
    }
    if (!BN_mod_mul(&u1, &u1, &u2, key->q, ctx)) {
        goto bnError;
    }
    if (!BN_mod_mul(&u2, &r, &u2, key->q, ctx)) {
        goto bnError;
    }
    if (!BN_mod_exp2_mont(&v, key->g, &u1, key->pub_key, &u2, key->p, ctx, mont)) {
        goto bnError;
    }
    if (!BN_mod(&u1, &v, key->q, ctx)) {
        goto bnError;
    }
    result = BN_ucmp(&u1, &r) == 0;
    goto done;

asnError:
    ERR_put_error(10, 108, c.error, 0, 0);
    goto done;
bnError:
    ERR_put_error(10, 108, 0x803, 0, 0);
done:
    if (integer) {
        ASN1_STRING_free(integer);
    }
    BN_free(&r);
    BN_free(&u1);
    BN_free(&u2);
    BN_free(&v);
    if (ctx) {
        BN_CTX_free(ctx);
    }
    return result;
}
