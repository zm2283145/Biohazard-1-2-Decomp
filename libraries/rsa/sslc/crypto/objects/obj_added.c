// cc: ee-gcc2.9-991111+as210 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > crypto > objects > obj_added.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (obj_dat.c).
   Support for objects added at run time: the table's hash and compare functions, one cleanup pass and the allocator
   of new numeric identifiers. */

/* crypto/objects/obj_dat.c */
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
#include <stdio.h>
#include <ctype.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/lhash/lhash.h"
#include "nethttp/sslc-2.1.0/crypto/asn1/asn1.h"
#include "nethttp/sslc-2.1.0/crypto/objects/objects.h"
#ifndef NOPROTO
#else
#endif
#define ADDED_DATA  0
#define ADDED_SNAME 1
#define ADDED_LNAME 2
#define ADDED_NID   3

typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;

unsigned int D_0071849C = 0x8c;

/* the next free object number */

// src: OPENBN ref/sslc-2.1.0/crypto/objects/obj_dat.c add_hash
unsigned long add_hash(ca)
ADDED_OBJ *ca;
{
    ASN1_OBJECT *a;
    int i;
    unsigned long ret = 0;
    unsigned char *p;

    a = ca->obj;
    switch (ca->type) {
    case ADDED_DATA:
        ret = a->length << 20L;
        p = (unsigned char *)a->data;
        for (i = 0; i < a->length; i++) {
            ret ^= p[i] << ((i * 3) % 24);
        }
        break;
    case ADDED_SNAME:
        ret = lh_strhash(a->sn);
        break;
    case ADDED_LNAME:
        ret = lh_strhash(a->ln);
        break;
    case ADDED_NID:
        ret = a->nid;
        break;
    /* SSL-C: no abort() */
    default:
        break;
    }
    ret &= 0x3fffffffL;
    ret |= ca->type << 30L;
    return (ret);
}

// src: OPENBN ref/sslc-2.1.0/crypto/objects/obj_dat.c add_cmp
int add_cmp(ca, cb)
ADDED_OBJ *ca, *cb;
{
    ASN1_OBJECT *a, *b;
    int i;

    i = ca->type - cb->type;
    if (i) {
        return (i);
    }
    a = ca->obj;
    b = cb->obj;
    switch (ca->type) {
    case ADDED_DATA:
        i = (a->length - b->length);
        if (i) {
            return (i);
        }
        return (memcmp(a->data, b->data, a->length));
    case ADDED_SNAME:
        if (a->sn == NULL) {
            return (-1);
        } else if (b->sn == NULL) {
            return (1);
        } else {
            return (strcmp(a->sn, b->sn));
        }
    case ADDED_LNAME:
        if (a->ln == NULL) {
            return (-1);
        } else if (b->ln == NULL) {
            return (1);
        } else {
            return (strcmp(a->ln, b->ln));
        }
    case ADDED_NID:
        return (a->nid - b->nid);
    default:
        /* RCOM: no abort(), as in add_hash */
        break;
    }
    return (1);
}

// src: OPENBN ref/sslc-2.1.0/crypto/objects/obj_dat.c cleanup1
void cleanup1(a) ADDED_OBJ *a;
{
    a->obj->nid = 0;
    a->obj->flags |= ASN1_OBJECT_FLAG_DYNAMIC | ASN1_OBJECT_FLAG_DYNAMIC_STRINGS | ASN1_OBJECT_FLAG_DYNAMIC_DATA;
}

/* Hands out the next num object numbers. */
// src: OPENBN ref/sslc-2.1.0/crypto/objects/obj_dat.c OBJ_new_nid
int OBJ_new_nid(int num) {
    int i = D_0071849C;

    D_0071849C += num;
    return i;
}
