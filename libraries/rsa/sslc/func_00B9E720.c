// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00B9E720.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: d2i_ASN1_OBJECT; code derived from SSLeay / OpenSSL. */

/* PAL d2i_ASN1_OBJECT, adapted from SSLeay 0.9.1b, crypto/asn1/a_object.c.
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

extern int ASN1_get_object(unsigned char **cursor, long *length, int *tag, int *tagClass, long available);

extern void *memcpy(void *dest, const void *source, size_t size);

extern ASN1_OBJECT *ASN1_OBJECT_new(void);

extern void ASN1_OBJECT_free(ASN1_OBJECT *object);

// src: PES6 src/overlays/https/func_00B9E720.c func_00B9E720
ASN1_OBJECT *d2i_ASN1_OBJECT(ASN1_OBJECT **out, unsigned char **input, long length) {
    ASN1_OBJECT *ret = 0;
    unsigned char *p;
    long len;
    int tag, tagClass, info, reason;

    if (!out || !*out || !((*out)->flags & 1)) {
        ret = ASN1_OBJECT_new();
        if (!ret) {
            return 0;
        }
    } else {
        ret = *out;
    }
    p = *input;
    info = ASN1_get_object(&p, &len, &tag, &tagClass, length);
    if ((info & 0x80) || len > length - (p - *input)) {
        reason = 101;
        goto error;
    }
    if (tag != 6) {
        reason = 114;
        goto error;
    }
    if (!ret->data || ret->length < len) {
        if (ret->data) {
            R_free(ret->data);
        }
        ret->data = R_malloc((int)len);
        ret->flags |= 8;
        if (!ret->data) {
            reason = 33;
            goto error;
        }
    }
    memcpy(ret->data, p, (int)len);
    ret->length = (int)len;
    ret->sn = 0;
    ret->ln = 0;
    p += len;
    if (out) {
        *out = ret;
    }
    *input = p;
    return ret;

error:
    ERR_put_error(13, 129, reason, 0, 0);
    if (ret && (!out || *out != ret)) {
        ASN1_OBJECT_free(ret);
    }
    return 0;
}
