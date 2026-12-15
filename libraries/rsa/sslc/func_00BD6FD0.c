// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BD6FD0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   rsa_verify_cb: SSLeay's RSA_verify: decrypts the signature and compares its algorithm and digest. */

/* Adapted from OpenSSL 0.9.1c, crypto/rsa/rsa_sign.c (RSA_verify). See THIRD_PARTY.md. */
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

typedef struct X509_sig_st {
    X509_ALGOR *algor;
    ASN1_STRING *digest;
} X509_SIG;

extern int RSA_size(RSA *rsa);

extern int RSA_public_decrypt(int length, unsigned char *from, unsigned char *to, RSA *rsa, int padding);

extern X509_SIG *d2i_X509_SIG(X509_SIG **out, unsigned char **input, long length);

extern int OBJ_obj2nid(ASN1_OBJECT *object), memcmp(const void *, const void *, unsigned int);

extern void X509_SIG_free(X509_SIG *sig), R_free(void *data);

extern void *memset(void *, int, unsigned int);

extern enum {
    RSA_LIBRARY = 4,
    RSA_VERIFY = 127,
    RSA_ALLOCATION_FAILURE = 33,
    RSA_BAD_SIGNATURE = 103,
    RSA_WRONG_SIGNATURE_LENGTH = 117,
    RSA_ALGORITHM_MISMATCH = 118
};

/* @bug: when the allocation fails the cleanup path wipes the null buffer. SSLeay does the same. */
// src: PES6 src/overlays/https/func_00BD6FD0.c func_00BD6FD0
int rsa_verify_cb(int type, unsigned char *digest, unsigned int length, unsigned char *encoded,
                  unsigned int encodedLength, RSA *rsa) {
    int decodedLength, valid = 0, algorithm;
    unsigned char *cursor, *buffer;
    X509_SIG *signature = 0;

    if (encodedLength != (unsigned int)RSA_size(rsa)) {
        ERR_put_error(RSA_LIBRARY, RSA_VERIFY, RSA_WRONG_SIGNATURE_LENGTH, 0, 0);
        return 0;
    }
    buffer = R_malloc(encodedLength);
    if (!buffer) {
        ERR_put_error(RSA_LIBRARY, RSA_VERIFY, RSA_ALLOCATION_FAILURE, 0, 0);
        goto cleanup;
    }
    decodedLength = RSA_public_decrypt((int)encodedLength, encoded, buffer, rsa, 1);
    if (decodedLength <= 0) {
        goto cleanup;
    }
    cursor = buffer;
    signature = d2i_X509_SIG(0, &cursor, (long)decodedLength);
    if (!signature) {
        goto cleanup;
    }
    algorithm = OBJ_obj2nid(signature->algor->algorithm);
    if (algorithm != type) {
        ERR_put_error(RSA_LIBRARY, RSA_VERIFY, RSA_ALGORITHM_MISMATCH, 0, 0);
        goto cleanup;
    }
    if ((unsigned int)signature->digest->length != length || memcmp(digest, signature->digest->data, length) != 0) {
        ERR_put_error(RSA_LIBRARY, RSA_VERIFY, RSA_BAD_SIGNATURE, 0, 0);
    } else {
        valid = 1;
    }

cleanup:
    if (signature) {
        X509_SIG_free(signature);
    }
    memset(buffer, 0, encodedLength);
    R_free(buffer);
    return valid;
}
