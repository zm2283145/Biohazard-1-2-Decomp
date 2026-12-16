// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00B9CF68.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: d2i_ASN1_type_bytes; code derived from SSLeay / OpenSSL. */

/* PAL d2i_ASN1_type_bytes, adapted from SSLeay 0.9.1b, crypto/asn1/a_bytes.c.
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

extern void ASN1_STRING_free(ASN1_STRING *string);

extern ASN1_STRING *ASN1_STRING_new(void);

extern ASN1_STRING *d2i_ASN1_BIT_STRING(ASN1_STRING **out, unsigned char **input, long length);

unsigned long D_00715230[32] = {
    0x00000000UL, 0x00000000UL, 0x00000000UL, 0x00000400UL,
    0x00000200UL, 0x00000000UL, 0x00000000UL, 0x00001000UL,
    0x00001000UL, 0x00001000UL, 0x00001000UL, 0x00001000UL,
    0x00001000UL, 0x00001000UL, 0x00001000UL, 0x00001000UL,
    0x00000000UL, 0x00000000UL, 0x00000001UL, 0x00000002UL,
    0x00000004UL, 0x00000008UL, 0x00000010UL, 0x00000000UL,
    0x00000000UL, 0x00000020UL, 0x00000040UL, 0x00000080UL,
    0x00000100UL, 0x00001000UL, 0x00000800UL, 0x00001000UL,
};

// src: PES6 src/overlays/https/func_00B9CF68.c func_00B9CF68
ASN1_STRING *d2i_ASN1_type_bytes(ASN1_STRING **out, unsigned char **input, long length, int types) {
    ASN1_STRING *ret = 0;
    unsigned char *p, *data;
    long len;
    int info, tag, tagClass;
    int reason = 0;

    p = *input;
    info = ASN1_get_object(&p, &len, &tag, &tagClass, length);
    if ((info & 0x80) || len > length - (p - *input)) {
        reason = 101;
        goto error;
    }
    if (tag >= 32) {
        reason = 135;
        goto error;
    }
    if (!(D_00715230[tag] & types)) {
        reason = 150;
        goto error;
    }
    if (tag == 3) {
        return d2i_ASN1_BIT_STRING(out, input, length);
    }

    if (!out || !*out) {
        ret = ASN1_STRING_new();
        if (!ret) {
            return 0;
        }
    } else {
        ret = *out;
    }
    if (len) {
        data = R_malloc((int)len + 1);
        if (!data) {
            reason = 33;
            goto error;
        }
        memcpy(data, p, (int)len);
        data[len] = 0;
        p += len;
    } else {
        data = 0;
    }
    if (ret->data) {
        R_free(ret->data);
    }
    ret->length = (int)len;
    ret->data = data;
    ret->type = tag;
    if (out) {
        *out = ret;
    }
    *input = p;
    return ret;

error:
    ERR_put_error(13, 134, reason, 0, 0);
    if (ret && (!out || *out != ret)) {
        ASN1_STRING_free(ret);
    }
    return 0;
}
