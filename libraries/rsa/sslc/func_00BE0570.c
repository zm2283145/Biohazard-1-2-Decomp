// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BE0570.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_X509_CINF: decodes a certificate's signed part, reading the unique identifiers and extensions only for the
   versions that have them. Derived from SSLeay / OpenSSL (notice below). */

/* PAL d2i_X509_CINF, adapted from crypto/asn1/x_cinf.c and asn1_mac.h
 * in SSLeay 0.9.1b. See THIRD_PARTY.md. */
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
#include "http/ssleay_091b_types.h"

typedef struct asn1_ctx_st {
    unsigned char *p;
    int eos, error, inf, tag, xclass;
    long slen;
    unsigned char *max, *q, **pp;
    int line;
} ASN1_CTX;

typedef struct X509_name_st X509_NAME;

typedef struct x509_cinf_st {
    ASN1_STRING *version, *serialNumber;
    X509_ALGOR *signature;
    X509_NAME *issuer;
    X509_VAL *validity;
    X509_NAME *subject;
    X509_PUBKEY *key;
    ASN1_STRING *issuerUID, *subjectUID;
    STACK *extensions;
} X509_CINF;

extern X509_CINF *X509_CINF_new(void);

extern void X509_CINF_free(X509_CINF *certificate);

extern int asn1_GetSequence(ASN1_CTX *ctx, long *length);

extern int ASN1_get_object(unsigned char **cursor, long *length, int *tag, int *tagClass, long available);

extern ASN1_STRING *d2i_ASN1_INTEGER(ASN1_STRING **value, unsigned char **cursor, long size);

extern ASN1_STRING *d2i_ASN1_BIT_STRING(ASN1_STRING **value, unsigned char **cursor, long size);

extern X509_ALGOR *d2i_X509_ALGOR(X509_ALGOR **value, unsigned char **cursor, long size);

extern X509_NAME *d2i_X509_NAME(X509_NAME **value, unsigned char **cursor, long size);

extern X509_VAL *d2i_X509_VAL(X509_VAL **value, unsigned char **cursor, long size);

extern X509_PUBKEY *d2i_X509_PUBKEY(X509_PUBKEY **value, unsigned char **cursor, long size);

extern void ASN1_STRING_free(ASN1_STRING *value);

extern char *sk_pop(STACK *stack);

extern X509_EXTENSION *d2i_X509_EXTENSION(X509_EXTENSION **value, unsigned char **cursor, long size);

extern void X509_EXTENSION_free(X509_EXTENSION *extension);

extern int asn1_Finish(ASN1_CTX *ctx);

extern void asn1_add_error(unsigned char *start, int offset);

#define READ_FIELD(field, decoder, sourceLine) { \
    c.q = c.p; \
    if (!decoder(&ret->field, &c.p, c.slen)) { \
        c.line = sourceLine; \
        goto error; \
    } \
    c.slen -= c.p - c.q; \
}

#define READ_OPTIONAL_UID(field, tag, sourceLine) { \
    if (c.slen && ((*c.p & ~0x20) == (0x80 | (tag)))) { \
        unsigned char originalTag = *c.p; \
        *c.p = (originalTag & ~0x1f) | 3; \
        READ_FIELD(field, d2i_ASN1_BIT_STRING, sourceLine); \
        *c.q = originalTag; \
    } \
}

// src: PES6 src/overlays/https/func_00BE0570.c func_00BE0570
X509_CINF *d2i_X509_CINF(X509_CINF **out, unsigned char **input, long length) {
    int version = 0;
    ASN1_CTX c;
    X509_CINF *ret = 0;

    c.pp = input;
    c.q = *input;
    c.error = 4;
    if (!out || !*out) {
        ret = X509_CINF_new();
        if (!ret) {
            c.line = 59;
            goto error;
        }
    } else {
        ret = *out;
    }
    c.p = *input;
    c.max = length == 0 ? 0 : c.p + length;
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 62;
        goto error;
    }
    if (*c.p == 0xa0) {
        if (c.slen && *c.p == 0xa0) {
            int info, tag, tagClass;
            long innerLength;
            c.q = c.p;
            info = ASN1_get_object(&c.p, &innerLength, &tag, &tagClass, c.slen);
            if ((info & 0x80) || innerLength > c.slen - (c.p - c.q)) {
                c.error = 5;
                c.line = 66;
                goto error;
            }
            if (!d2i_ASN1_INTEGER(&ret->version, &c.p, innerLength)) {
                c.line = 66;
                goto error;
            }
            c.slen -= c.p - c.q;
        }
        if (ret->version->data) {
            version = ret->version->data[0];
        }
    } else if (ret->version) {
        ASN1_STRING_free(ret->version);
        ret->version = 0;
    }

    READ_FIELD(serialNumber, d2i_ASN1_INTEGER, 78);
    READ_FIELD(signature, d2i_X509_ALGOR, 79);
    READ_FIELD(issuer, d2i_X509_NAME, 80);
    READ_FIELD(validity, d2i_X509_VAL, 81);
    READ_FIELD(subject, d2i_X509_NAME, 82);
    READ_FIELD(key, d2i_X509_PUBKEY, 83);
    if (version >= 1) {
        if (ret->issuerUID) {
            ASN1_STRING_free(ret->issuerUID);
            ret->issuerUID = 0;
        }
        if (ret->subjectUID) {
            ASN1_STRING_free(ret->subjectUID);
            ret->subjectUID = 0;
        }
        READ_OPTIONAL_UID(issuerUID, 1, 97);
        READ_OPTIONAL_UID(subjectUID, 2, 99);
    }
    if (version >= 2) {
        if (ret->extensions) {
            while (ret->extensions->num) {
                X509_EXTENSION_free((X509_EXTENSION *)sk_pop(ret->extensions));
            }
        }
        if (c.slen && *c.p == 0xa3) {
            int info, tag, tagClass;
            long innerLength;
            c.q = c.p;
            info = ASN1_get_object(&c.p, &innerLength, &tag, &tagClass, c.slen);
            if ((info & 0x80) || innerLength > c.slen - (c.p - c.q)) {
                c.error = 5;
                c.line = 108;
                goto error;
            }
            if (!d2i_ASN1_SET(&ret->extensions, &c.p, innerLength, (char *(*)())d2i_X509_EXTENSION,
                              (void (*)())X509_EXTENSION_free, 16, 0)) {
                c.line = 108;
                goto error;
            }
            c.slen -= c.p - c.q;
        }
    }

    if (!asn1_Finish(&c)) {
        c.line = 110;
        goto error;
    }
    *input = c.p;
    if (out) {
        *out = ret;
    }
    return ret;

error:
    ERR_put_error(13, 162, c.error, 0, 0);
    asn1_add_error(*input, (int)(c.q - *input));
    if (ret && (!out || *out != ret)) {
        X509_CINF_free(ret);
    }
    return 0;
}
