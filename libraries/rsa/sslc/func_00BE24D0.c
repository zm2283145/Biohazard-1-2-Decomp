// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BE24D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_PUBKEY_set: builds a public key info record from a key, with DSA parameters when they are to be saved.
   Derived from SSLeay / OpenSSL (notice below). */

/* PAL X509_PUBKEY_set, adapted from SSLeay 0.9.1b, crypto/asn1/x_pubkey.c.
 * See THIRD_PARTY.md. */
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
#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern X509_PUBKEY *X509_PUBKEY_new(void);

extern void X509_PUBKEY_free(X509_PUBKEY *key);

extern int EVP_PKEY_key_type(void *key);

extern ASN1_OBJECT *OBJ_nid2obj(int nid);

extern void ASN1_OBJECT_free(ASN1_OBJECT *object);

extern ASN1_TYPE *ASN1_TYPE_new(void);

extern void ASN1_TYPE_free(ASN1_TYPE *value);

extern ASN1_STRING *ASN1_STRING_new(void);

extern int ASN1_STRING_set(ASN1_STRING *string, unsigned char *data, int size);

extern int i2d_DSAparams(DSA *dsa, unsigned char **output);

extern int i2d_PublicKey(EVP_PKEY *key, unsigned char **output);

extern int R_locked_add(int *reference, int amount, int lock, char *file, int line);

char D_0071FAC0[48] = "./crypto/asn1/../../crypto/asn1/x_pubkey.c";

// src: PES6 src/overlays/https/func_00BE24D0.c func_00BE24D0
int X509_PUBKEY_set(X509_PUBKEY **out, EVP_PKEY *key) {
    int ok = 0;
    X509_PUBKEY *pk;
    X509_ALGOR *algorithm;
    ASN1_OBJECT *object;
    unsigned char *buffer, *p;
    int length;

    if (!out) {
        return 0;
    }
    pk = X509_PUBKEY_new();
    if (!pk) {
        goto error;
    }
    algorithm = pk->algor;
    object = OBJ_nid2obj(EVP_PKEY_key_type(key));
    if (!object) {
        goto error;
    }
    ASN1_OBJECT_free(algorithm->algorithm);
    algorithm->algorithm = object;

    if (!key->save_parameters || key->type == 6) {
        if (!algorithm->parameter || algorithm->parameter->type != 5) {
            ASN1_TYPE_free(algorithm->parameter);
            algorithm->parameter = ASN1_TYPE_new();
            algorithm->parameter->type = 5;
        }
    } else if (key->type == 116) {
        unsigned char *cursor;
        DSA *dsa = key->pkey.dsa;
        dsa->write_params = 0;
        ASN1_TYPE_free(algorithm->parameter);
        length = i2d_DSAparams(dsa, 0);
        p = R_malloc(length);
        cursor = p;
        i2d_DSAparams(dsa, &cursor);
        algorithm->parameter = ASN1_TYPE_new();
        algorithm->parameter->type = 16;
        algorithm->parameter->value.sequence = ASN1_STRING_new();
        ASN1_STRING_set(algorithm->parameter->value.sequence, p, length);
        R_free(p);
    } else {
        ERR_put_error(11, 210, 153, 0, 0);
        goto error;
    }
    length = i2d_PublicKey(key, 0);
    buffer = R_malloc(length + 1);
    if (!buffer) {
        goto error;
    }
    p = buffer;
    i2d_PublicKey(key, &p);
    if (!ASN1_STRING_set(pk->public_key, buffer, length)) {
        goto error;
    }
    R_free(buffer);

    R_locked_add(&key->references, 1, 10, D_0071FAC0 /* "./crypto/asn1/../../crypto/asn1/x_pubkey.c" */, 150);
    pk->pkey = key;
    if (*out) {
        X509_PUBKEY_free(*out);
    }
    *out = pk;
    pk = 0;
    ok = 1;

error:
    if (pk) {
        X509_PUBKEY_free(pk);
    }
    return ok;
}
