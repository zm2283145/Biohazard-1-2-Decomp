// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > crypto > x509 > x509_lu.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (x509_lu.c).
   The certificate store's object table (hash and compare by subject), X509_STORE_new, reference counting of stored
   objects and X509_check_private_key. */

/* crypto/x509/x509_lu.c */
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
#define x509_store_meth D_00719AB0
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/lhash/lhash_2.h"
#include "ssl/crypto/x509/x509_2.h"

extern STACK *x509_store_meth;

/* SSL-C: compares the key type with EVP_PKEY_key_type, and RSA keys with RSA_get and memcmp. */
// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_lu.c x509_object_hash
unsigned long x509_object_hash(a)
X509_OBJECT *a;
{
    unsigned long h;

    /* SSL-C: no X509_LU_CRL case and no abort(). */

    switch (a->type) {
    case X509_LU_X509:
        h = X509_NAME_hash(X509_get_subject_name(a->data.x509));
        break;

    default:
        h = 0;
    }
    return (h);
}

// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_lu.c x509_object_cmp
int x509_object_cmp(a, b)
X509_OBJECT *a, *b;
{
    int ret;

    ret = (a->type - b->type);
    if (ret) {
        return (ret);
    }
    /* SSL-C: as above, only X509_LU_X509, default 0, no abort(). */

    switch (a->type) {
    case X509_LU_X509:
        ret = X509_subject_name_cmp(a->data.x509, b->data.x509);
        break;
    default:
        ret = 0;
        break;
    }
    return (ret);
}

// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_lu.c X509_STORE_new
X509_STORE *X509_STORE_new() {
    X509_STORE *ret;

    if ((ret = (X509_STORE *)Malloc(sizeof(X509_STORE))) == NULL) {
        return (NULL);
    }
    ret->certs = lh_new(x509_object_hash, x509_object_cmp);
    ret->cache = 1;
    ret->get_cert_methods = sk_new_null();
    ret->verify = NULL;
    ret->verify_cb = NULL;
    memset(&ret->ex_data, 0, sizeof(CRYPTO_EX_DATA));
    ret->references = 1;
    CRYPTO_new_ex_data(x509_store_meth, (char *)ret, &(ret->ex_data));
    return (ret);
}

/* SSL-C: only certificates are counted. */
// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_lu.c X509_OBJECT_free_contents
void X509_OBJECT_up_ref_count(a) X509_OBJECT *a;
{
    switch (a->type) {
    case X509_LU_X509:
        X509_reference_inc(a->data.x509);
        break;
    }
}

// src: OPENBN ref/sslc-2.1.0/crypto/x509/x509_lu.c X509_check_private_key
int X509_check_private_key(x, k)
X509 *x;
EVP_PKEY *k;
{
    EVP_PKEY *xk = NULL;
    int ok = 0;
    int xktype;
    unsigned char *na, *nb;
    int la, lb;

    xk = X509_get_pubkey(x);
    xktype = EVP_PKEY_key_type(xk);
    if (xktype != EVP_PKEY_key_type(k)) {
        goto err;
    }
    switch (xktype) {
    case EVP_PKEY_RSA:
        if (RSA_get(xk->pkey.rsa, 16, &na, &la)) {
            goto err;
        }
        if (RSA_get(k->pkey.rsa, 16, &nb, &lb)) {
            goto err;
        }
        if (la != lb || memcmp(na, nb, la) != 0) {
            goto err;
        }
        if (RSA_get(xk->pkey.rsa, 17, &na, &la)) {
            goto err;
        }
        if (RSA_get(k->pkey.rsa, 17, &nb, &lb)) {
            goto err;
        }
        if (la != lb || memcmp(na, nb, la) != 0) {
            goto err;
        }
        break;
    case EVP_PKEY_DSA:
        if (BN_cmp(xk->pkey.dsa->pub_key, k->pkey.dsa->pub_key) != 0) {
            goto err;
        }
        break;
    case EVP_PKEY_DH:
        goto err;
    default:
        goto err;
    }

    ok = 1;
err:
    return (ok);
}

#ifdef VERSION_F2
unsigned int __tbl_D_00719AB0_f2_0[2] __asm__("D_00719AB0") __attribute__((section(".data.D_00719AB0"))) = {
    0x00000000U, 0x00000000U,
};
#else
unsigned int __tbl_D_00719AB0_f1_0[2] __asm__("D_00719AB0") __attribute__((section(".data.D_00719AB0"))) = {
    0x00000000U, 0x00000000U,
};
#endif
