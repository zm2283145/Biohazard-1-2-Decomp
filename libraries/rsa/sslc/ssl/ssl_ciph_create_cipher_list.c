// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > ssl > ssl_ciph_create_cipher_list.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (ssl_ciph.c).
   ssl_create_cipher_list: builds the ordered cipher list from a rule string of names, aliases and hex identifiers,
   leaving out algorithms that are not available. */

/* ssl/ssl_ciph.c */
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
#define cipher_aliases D_00719378
#define cmp_by_id cmp_by_num
#include <stdio.h>
#include "nethttp/sslc-2.1.0/crypto/objects/objects.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#undef ERR_file_name
#define SSL_ENC_DES_IDX     0
#define SSL_ENC_3DES_IDX    1
#define SSL_ENC_RC4_IDX     2
#define SSL_ENC_RC2_IDX     3
#define SSL_ENC_IDEA_IDX    4
#define SSL_ENC_eFZA_IDX    5
#define SSL_ENC_NUM_IDX     7


#define SSL_MD_MD5_IDX  0
#define SSL_MD_SHA1_IDX 1
#define SSL_MD_NUM_IDX  2


#define CIPHER_ADD  1
#define CIPHER_KILL 2
#define CIPHER_DEL  3
#define CIPHER_ORD  4

typedef struct cipher_choice_st {
    char *name;
    int type;
    unsigned long algorithms;
    unsigned long mask;
    int single;
    unsigned long id;
} CIPHER_CHOICE;

typedef struct cipher_order_st {
    SSL_CIPHER *cipher;
    int active;
    int dead;
    struct cipher_order_st *next, *prev;
} CIPHER_ORDER;

#ifdef VERSION_F2
#define D_0071F3F8 D_0070E3F8
#define D_0071F3F0 D_0070E3F0
#define D_0071F3E8 D_0070E3E8
#define D_0071F3E0 D_0070E3E0
#define D_0071F3D8 D_0070E3D8
#define D_0071F3D0 D_0070E3D0
#define D_0071F3C0 D_0070E3C0
#define D_0071F3B8 D_0070E3B8
#define D_0071F3B0 D_0070E3B0
#define D_0071F3A8 D_0070E3A8
#define D_0071F3A0 D_0070E3A0
#define D_0071F398 D_0070E398
#define D_0071F360 D_0070E360
#define D_0071F358 D_0070E358
#define D_0071F340 D_0070E340
#define D_0071F338 D_0070E338
#define D_0071F328 D_0070E328
#define D_0071F320 D_0070E320
#define D_0071F318 D_0070E318
#define D_0071F310 D_0070E310
#define D_0071F2F8 D_0070E2F8
#define D_0071F2F0 D_0070E2F0
#define D_0071F2E8 D_0070E2E8
#define D_0071F2E0 D_0070E2E0
#define D_0071F2D0 D_0070E2D0
#endif
extern char D_0071F3F8[];
extern char D_0071F3F0[];
extern char D_0071F3E8[];
extern char D_0071F3E0[];
extern char D_0071F3D8[];
extern char D_0071F3D0[];
extern char D_0071F3C8[];
extern char D_0071F3C0[];
extern char D_0071F3B8[];
extern char D_0071F3B0[];
extern char D_0071F3A8[];
extern char D_0071F3A0[];
extern char D_0071F398[];
extern char D_0071F390[];
extern char D_0071F388[];
extern char D_0071F380[];
extern char D_0071F378[];
extern char D_0071F370[];
extern char D_0071F368[];
extern char D_0071F360[];
extern char D_0071F358[];
extern char D_0071F350[];
extern char D_0071F348[];
extern char D_0071F340[];
extern char D_0071F338[];
extern char D_0071F330[];
extern char D_0071F328[];
extern char D_0071F320[];
extern char D_0071F318[];
extern char D_0071F310[];
extern char D_0071F308[];
extern char D_0071F300[];
extern char D_0071F2F8[];
extern char D_0071F2F0[];
extern char D_0071F2E8[];
extern char D_0071F2E0[];
extern char D_0071F2D0[];

EVP_CIPHER *ssl_cipher_methods[SSL_ENC_NUM_IDX] = {0};
EVP_MD *ssl_digest_methods[SSL_MD_NUM_IDX] = {0};
SSL_CIPHER cipher_aliases[37] = {
    { 0, D_0071F3F8, 0x0UL, 0xFFFFFFFFUL, 0x0UL, 0xFFFFFFFFUL },
    { 0, D_0071F3F0, 0x0UL, 0x1UL, 0x0UL, 0x1FUL },
    { 0, D_0071F3E8, 0x0UL, 0x2UL, 0x0UL, 0x1FUL },
    { 0, D_0071F3E0, 0x0UL, 0x4UL, 0x0UL, 0x1FUL },
    { 0, D_0071F3D8, 0x0UL, 0x10UL, 0x0UL, 0x1FUL },
    { 0, D_0071F3D0, 0x0UL, 0x8UL, 0x0UL, 0x1FUL },
    { 0, D_0071F3C8, 0x0UL, 0x16UL, 0x0UL, 0x1FUL },
    { 0, D_0071F3C0, 0x0UL, 0x2F0UL, 0x0UL, 0x3FFUL },
    { 0, D_0071F3B8, 0x0UL, 0x20UL, 0x0UL, 0x3E0UL },
    { 0, D_0071F3B0, 0x0UL, 0x40UL, 0x0UL, 0x3E0UL },
    { 0, D_0071F3A8, 0x0UL, 0x80UL, 0x0UL, 0x3E0UL },
    { 0, D_0071F3A0, 0x0UL, 0x100UL, 0x0UL, 0x3E0UL },
    { 0, D_0071F398, 0x0UL, 0x200UL, 0x0UL, 0x3E0UL },
    { 0, D_0071F390, 0x0UL, 0x40UL, 0x0UL, 0x3E0UL },
    { 0, D_0071F388, 0x0UL, 0x400UL, 0x0UL, 0x1FC00UL },
    { 0, D_0071F380, 0x0UL, 0x800UL, 0x0UL, 0x1FC00UL },
    { 0, D_0071F378, 0x0UL, 0x1000UL, 0x0UL, 0x1FC00UL },
    { 0, D_0071F370, 0x0UL, 0x2000UL, 0x0UL, 0x1FC00UL },
    { 0, D_0071F368, 0x0UL, 0x4000UL, 0x0UL, 0x1FC00UL },
    { 0, D_0071F360, 0x0UL, 0x10000UL, 0x0UL, 0x1FC00UL },
    { 0, D_0071F358, 0x0UL, 0x8000UL, 0x0UL, 0x1FC00UL },
    { 0, D_0071F350, 0x0UL, 0x20000UL, 0x0UL, 0x60000UL },
    { 0, D_0071F348, 0x0UL, 0x40000UL, 0x0UL, 0x60000UL },
    { 0, D_0071F340, 0x0UL, 0x40000UL, 0x0UL, 0x60000UL },
    { 0, D_0071F338, 0x0UL, 0x10000UL, 0x0UL, 0x1FC00UL },
    { 0, D_0071F330, 0x0UL, 0x21UL, 0x0UL, 0x3FFUL },
    { 0, D_0071F328, 0x0UL, 0x110UL, 0x0UL, 0x3FFUL },
    { 0, D_0071F320, 0x0UL, 0x8088UL, 0x0UL, 0x1FFFFUL },
    { 0, D_0071F318, 0x0UL, 0x100000UL, 0x0UL, 0x300000UL },
    { 0, D_0071F310, 0x0UL, 0x100000UL, 0x0UL, 0x300000UL },
    { 0, D_0071F308, 0x0UL, 0x400000UL, 0x0UL, 0xC00000UL },
    { 0, D_0071F300, 0x0UL, 0x800000UL, 0x0UL, 0xC00000UL },
    { 0, D_0071F2F8, 0x0UL, 0x800000UL, 0x0UL, 0xC00000UL },
    { 0, D_0071F2F0, 0x0UL, 0x1000000UL, 0x0UL, 0x7000000UL },
    { 0, D_0071F2E8, 0x0UL, 0x2000000UL, 0x0UL, 0x7000000UL },
    { 0, D_0071F2E0, 0x0UL, 0x4000000UL, 0x0UL, 0x7000000UL },
    { 0, D_0071F2D0, 0x0UL, 0x1521021UL, 0x408UL, 0x37FFFFUL },
};
int init_ciphers = 1;

void load_ciphers();

int cmp_by_name();

int cmp_by_id();

void load_ciphers();

#define ITEM_SEP(a) \
    (((a) == ':') || ((a) == ' ') || ((a) == ';') || ((a) == ','))

void ll_append_tail();

// src: OPENBN ref/sslc-2.1.0/ssl/ssl_ciph.c ssl_create_cipher_list
#line 309

#ifndef VERSION_F2
char D_0071F2D0[16] = "RC4-64-MD5";

char D_0071F2E0[16] =
    "HIGH\0\0\0\0"
    "MEDIUM";

char D_0071F2F0[16] =
    "LOW\0\0\0\0\0"
    "TLSv1";
#endif

char D_0071F300[16] =
    "SSLv3\0\0\0"
    "SSLv2";

#ifndef VERSION_F2
char D_0071F310[16] =
    "EXPORT\0\0"
    "EXP";

char D_0071F320[16] =
    "FZA\0\0\0\0\0"
    "ADH";
#endif

char D_0071F330[16] =
    "RSA\0\0\0\0\0"
    "NULL";

#ifndef VERSION_F2
char D_0071F340[16] =
    "SHA\0\0\0\0\0"
    "SHA1";
#endif

char D_0071F350[16] =
    "MD5\0\0\0\0\0"
    "eFZA";

#ifndef VERSION_F2
char D_0071F360[16] =
    "eNULL\0\0\0"
    "IDEA";
#endif

char D_0071F370[16] =
    "RC2\0\0\0\0\0"
    "RC4";

char D_0071F380[16] =
    "3DES\0\0\0\0"
    "DES";

char D_0071F390[16] =
    "DSS\0\0\0\0\0"
    "aDH";

#ifdef VERSION_F2
char D_0070E2D0[16] = "RC4-64-MD5";

char D_0070E2E0[16] =
    "HIGH\0\0\0\0"
    "MEDIUM";

char D_0070E2F0[16] =
    "LOW\0\0\0\0\0"
    "TLSv1";

char D_0070E310[16] =
    "EXPORT\0\0"
    "EXP";

char D_0070E320[16] =
    "FZA\0\0\0\0\0"
    "ADH";

char D_0070E340[16] =
    "SHA\0\0\0\0\0"
    "SHA1";

char D_0070E360[16] =
    "eNULL\0\0\0"
    "IDEA";

char D_0070E3A0[16] =
    "aNULL\0\0\0"
    "aFZA";

char D_0070E3B0[16] =
    "aDSS\0\0\0\0"
    "aRSA";

char D_0070E3C0[16] = {
    69, 68, 72, 0, 0, 0, 0, 0, 68, 72, 0, 0, 0, 0, 0, 0,
};

char D_0070E3D0[16] =
    "kFZA\0\0\0\0"
    "kEDH";

char D_0070E3E0[16] =
    "kDHd\0\0\0\0"
    "kDHr";

char D_0070E3F0[16] =
    "kRSA\0\0\0\0"
    "ALL";
#else
char D_0071F3A0[16] =
    "aNULL\0\0\0"
    "aFZA";

char D_0071F3B0[8] = "aDSS";

char D_0071F3B8[8] = "aRSA";

char D_0071F3C0[16] = {
    69, 68, 72, 0, 0, 0, 0, 0, 68, 72, 0, 0, 0, 0, 0, 0,
};

char D_0071F3D0[16] =
    "kFZA\0\0\0\0"
    "kEDH";

char D_0071F3E0[16] =
    "kDHd\0\0\0\0"
    "kDHr";

char D_0071F3F0[16] =
    "kRSA\0\0\0\0"
    "ALL";
#endif

STACK *ssl_create_cipher_list(ssl_method, cipher_list, cipher_list_by_id, str)
SSL_METHOD *ssl_method;
STACK **cipher_list, **cipher_list_by_id;
char *str;
{
    SSL_CIPHER *c;
    char *l;
    STACK *ret = NULL, *ok = NULL;
#define CL_BUF  40
    char buf[CL_BUF];
    char *tmp_str = NULL;
    unsigned long mask, algorithms, ma;
    char *start;
    int i, j, k, num = 0, ch, multi;
    int rule;
    unsigned long al;
    STACK *ca_list = NULL, *ca_list2 = NULL;
    int current_x, num_x;
    CIPHER_CHOICE *ops = NULL;
    CIPHER_ORDER *list = NULL, *head = NULL, *tail = NULL, *curr, *tail2, *curr2;
    int list_num;
    int type;
    int single;
    unsigned long id;
    char *name;
    SSL_CIPHER c_tmp, *cp;

    if (str == NULL) {
        return (NULL);
    }

    if (strncmp(str, "DEFAULT", 7) == 0) {
        i = strlen(str) + 2 + strlen(SSL_DEFAULT_CIPHER_LIST);
        if ((tmp_str = Malloc(i)) == NULL) {
#line 295 /* the line number is part of the binary */
            SSLerr(166, ERR_R_MALLOC_FAILURE);
            goto err;
        }
        strcpy(tmp_str, SSL_DEFAULT_CIPHER_LIST);
        strcat(tmp_str, ":");
        strcat(tmp_str, &(str[7]));
        str = tmp_str;
    }
    if (init_ciphers) {
        load_ciphers();
    }

    mask = SSL_kFZA;
    /* SSL-C: the NO_DSA/NO_DH/... ifdefs are runtime guards */

    if (!SSL_feature_test(2)) {
        mask |= SSL_aDSS;
    }
    if (!SSL_feature_test(1)) {
        mask |= 0x216L;
    }
    if (!SSL_feature_test(4)) {
        mask |= 0x10000L;
    }
    if (!SSL_feature_test(8)) {
        mask |= 0x100L;
    }

    mask |= (ssl_cipher_methods[SSL_ENC_DES_IDX] == NULL) ? SSL_DES : 0;
    mask |= (ssl_cipher_methods[SSL_ENC_3DES_IDX] == NULL) ? SSL_3DES : 0;
    mask |= (ssl_cipher_methods[SSL_ENC_RC4_IDX] == NULL) ? SSL_RC4 : 0;
    mask |= (ssl_cipher_methods[SSL_ENC_RC2_IDX] == NULL) ? SSL_RC2 : 0;
    mask |= (ssl_cipher_methods[SSL_ENC_IDEA_IDX] == NULL) ? SSL_IDEA : 0;
    mask |= (ssl_cipher_methods[SSL_ENC_eFZA_IDX] == NULL) ? SSL_eFZA : 0;

    mask |= (ssl_digest_methods[SSL_MD_MD5_IDX] == NULL) ? SSL_MD5 : 0;
    mask |= (ssl_digest_methods[SSL_MD_SHA1_IDX] == NULL) ? SSL_SHA1 : 0;

    num = ssl_method->num_ciphers();

    if ((ret = (STACK *)sk_new(NULL)) == NULL) {
        goto err;
    }
    if ((ca_list = (STACK *)sk_new(cmp_by_name)) == NULL) {
        goto err;
    }
    if ((ca_list2 = (STACK *)sk_new(cmp_by_id)) == NULL) {
        goto err;
    }

    if ((list = (CIPHER_ORDER *)Malloc(sizeof(CIPHER_ORDER) * num + 1)) == NULL) {
        goto err;
    }

    /* Get the initial list of ciphers */
    list_num = 0;
    for (i = 0; i < num; i++) {
        c = ssl_method->get_cipher((unsigned int)i);
        /* drop those that use any of that is not available */
        if ((c != NULL) && c->valid && !(c->algorithms & mask)) {
            list[list_num].cipher = c;
            list[list_num].next = NULL;
            list[list_num].prev = NULL;
            list[list_num].active = 0;
            list_num++;
            if (!sk_push(ca_list, (char *)c)) {
                goto err;
            }
            if (!sk_push(ca_list2, (char *)c)) {
                goto err;
            }
        }
    }

    for (i = 1; i < list_num - 1; i++) {
        list[i].prev = &(list[i - 1]);
        list[i].next = &(list[i + 1]);
    }
    if (list_num > 0) {
        head = &(list[0]);
        head->prev = NULL;
        head->next = &(list[1]);
        tail = &(list[list_num - 1]);
        if (list_num < 2) {
            tail->prev = NULL;
        } else {
            tail->prev = &(list[list_num - 2]);
        }
        tail->next = NULL;
    }

    /* special case */
    cipher_aliases[0].algorithms = ~mask;

    /* get the aliases */
    k = sizeof(cipher_aliases) / sizeof(SSL_CIPHER);
    for (j = 0; j < k; j++) {
        al = cipher_aliases[j].algorithms;
        /* Drop those that are not relevent */
        if ((al & mask) == al) {
            continue;
        }
        if (!sk_push(ca_list, (char *)&(cipher_aliases[j]))) {
            goto err;
        }
    }

    /* ca_list now holds a 'stack' of SSL_CIPHERS, some real, some
     * 'aliases' */

    /* how many parameters are there? */
    num = 1;
    for (l = str; *l; l++) {
        if (ITEM_SEP(*l)) {
            num++;
        }
    }
    ops = (CIPHER_CHOICE *)Malloc(sizeof(CIPHER_CHOICE) * num);
    if (ops == NULL) {
        goto err;
    }
    memset(ops, 0, sizeof(CIPHER_CHOICE) * num);

    /* we now parse the input string and create our operations */
    l = str;
    i = 0;
    current_x = 0;

    for (;;) {
        ch = *l;

        if (ch == '\0') {
            break;
        }

        if (ch == '-') {
            rule = CIPHER_DEL;
            l++;
        } else if (ch == '+') {
            rule = CIPHER_ORD;
            l++;
        } else if (ch == '!') {
            rule = CIPHER_KILL;
            l++;
        } else {
            rule = CIPHER_ADD;
        }

        if (ITEM_SEP(ch)) {
            l++;
            continue;
        }

        start = l;
        for (;;) {
            ch = *l;
            i = 0;
            while (((ch >= 'A') && (ch <= 'Z')) || ((ch >= '0') && (ch <= '9')) || ((ch >= 'a') && (ch <= 'z')) ||
                   (ch == '-')) {
                buf[i] = ch;
                ch = *(++l);
                i++;
                if (i >= (CL_BUF - 2)) {
                    break;
                }
            }
            buf[i] = '\0';

            /* check for multi-part specification */
            if (ch == '+') {
                multi = 1;
                l++;
                /* SSL-C: after a '+' another name must start,
                 * otherwise the whole element is skipped */
                if (!(((*l >= 'A') && (*l <= 'Z')) || ((*l >= '0') && (*l <= '9')) || ((*l >= 'a') && (*l <= 'z')) ||
                      (*l == '-'))) {
                    while (!ITEM_SEP(*l) && (*l != '\0')) {
                        l++;
                    }
                    goto end_loop;
                }
            } else {
                multi = 0;
                /* SSL-C: the name must end on a separator */
                if (!((ITEM_SEP(*l) || (*l == '\0')) && (i != 0))) {
                    while (!ITEM_SEP(*l) && (*l != '\0')) {
                        l++;
                    }
                    goto end_loop;
                }
            }

            c_tmp.name = buf;
            j = sk_find(ca_list, (char *)&c_tmp);
            if (j < 0) {
                /* SSL-C: not a name: try the id of the cipher
                 * in hex ("0x0300000A") */
                char *p = buf;
                unsigned long val = 0;

                if ((p[0] == '0') && (p[1] == 'x')) {
                    p += 2;
                }
                while (*p) {
                    val <<= 4;
                    if ((*p >= '0') && (*p <= '9')) {
                        val += *p - '0';
                    } else if ((*p >= 'A') && (*p <= 'F')) {
                        val += *p - 'A' + 10;
                    } else if ((*p >= 'a') && (*p <= 'f')) {
                        val += *p - 'a' + 10;
                    } else {
                        goto end_loop;
                    }
                    p++;
                }
                c_tmp.id = val;
                j = sk_find(ca_list2, (char *)&c_tmp);
                if (j < 0) {
                    goto end_loop;
                } else {
                    cp = (SSL_CIPHER *)sk_value(ca_list2, j);
                    ops[current_x].id = cp->id;
                }
            } else {
                cp = (SSL_CIPHER *)sk_value(ca_list, j);
                ops[current_x].id = 0;
            }
            ops[current_x].type = rule;
            ops[current_x].name = cp->name;
            ops[current_x].algorithms |= cp->algorithms;
            /* We add the SSL_SSL_MASK so we can match the
             * SSLv2 and SSLv3 versions of RC4-MD5 */
            ops[current_x].mask |= cp->mask;
            ops[current_x].single = (cp->valid == 1);
            if (!multi || ops[current_x].single) {
                break;
            }
        }
        current_x++;
        if (ch == '\0') {
            break;
        }
    end_loop:
        /* Make sure we scan until the next valid start point */
        while ((*l != '\0') && ITEM_SEP(*l)) {
            l++;
        }
    }

    num_x = current_x;
    current_x = 0;

    /* We will now process the list of ciphers, once for each category, to
     * decide what we should do with it. */
    for (j = 0; j < num_x; j++) {
        algorithms = ops[j].algorithms;
        type = ops[j].type;
        mask = ops[j].mask;
        name = ops[j].name;
        single = ops[j].single;
        id = ops[j].id;

        curr = head;
        curr2 = head;
        tail2 = tail;
        for (;;) {
            if ((curr == NULL) || (curr == tail2)) {
                break;
            }
            curr = curr2;
            curr2 = curr->next;

            cp = curr->cipher;
            /* SSL-C: a single cipher is chosen by name, and one
             * given by id only by id */
            if (single && strcmp(name, cp->name)) {
                continue;
            }
            if (id && (cp->id != id)) {
                continue;
            }
            ma = mask & cp->algorithms;
            if ((ma == 0) || ((ma & algorithms) != ma)) {
                /* does not apply */
                continue;
            }

            /* add the cipher if it has not been added yet. */
            if (type == CIPHER_ADD) {
                if (!curr->active) {
                    ll_append_tail(&head, curr, &tail);
                    curr->active = 1;
                }
            }
            /* Move the added cipher to this location */
            else if (type == CIPHER_ORD) {
                if (curr->active) {
                    ll_append_tail(&head, curr, &tail);
                }
            } else if (type == CIPHER_DEL) {
                curr->active = 0;
            }
            if (type == CIPHER_KILL) {
                if (head == curr) {
                    head = curr->next;
                } else {
                    curr->prev->next = curr->next;
                }
                if (tail == curr) {
                    tail = curr->prev;
                }
                curr->active = 0;
                if (curr->next != NULL) {
                    curr->next->prev = curr->prev;
                }
                if (curr->prev != NULL) {
                    curr->prev->next = curr->next;
                }
                curr->next = NULL;
                curr->prev = NULL;
            }
        }
    }

    for (curr = head; curr != NULL; curr = curr->next) {
        if (curr->active) {
            sk_push(ret, (char *)curr->cipher);
#ifdef CIPHER_DEBUG
            printf("<%s>\n", curr->cipher->name);
#endif
        }
    }

    if (cipher_list != NULL) {
        if (*cipher_list != NULL) {
            sk_free(*cipher_list);
        }
        *cipher_list = ret;
        if (*cipher_list == NULL) {
            goto err;
        }
    }

    if (cipher_list_by_id != NULL) {
        if (*cipher_list_by_id != NULL) {
            sk_free(*cipher_list_by_id);
        }
        *cipher_list_by_id = sk_dup(ret);
        if (*cipher_list_by_id == NULL) {
            goto err;
        }
        sk_set_cmp_func(*cipher_list_by_id, ssl_cipher_ptr_id_cmp);
    }

    ok = ret;
    ret = NULL;
err:
    if (tmp_str) {
        Free(tmp_str);
    }
    if (ops != NULL) {
        Free(ops);
    }
    if (ret != NULL) {
        sk_free(ret);
    }
    if (ca_list != NULL) {
        sk_free(ca_list);
    }
    if (ca_list2 != NULL) {
        sk_free(ca_list2);
    }
    if (list != NULL) {
        Free(list);
    }
    return (ok);
}
