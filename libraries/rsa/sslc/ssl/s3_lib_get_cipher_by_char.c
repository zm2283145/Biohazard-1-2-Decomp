// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > ssl > s3_lib_get_cipher_by_char.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_lib.c).
   ssl3_get_cipher_by_char: finds an SSL 3 cipher by its two wire bytes, sorting the table on first use. */

/* ssl/s3_lib.c */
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
#define ssl3_ciphers D_00718C38
#include <stdio.h>
#include "nethttp/sslc-2.1.0/crypto/objects/objects.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#define SSL3_NUM_CIPHERS    (sizeof(ssl3_ciphers)/sizeof(SSL_CIPHER))
#ifndef NOPROTO
#else
#endif

extern SSL_CIPHER ssl3_ciphers[35];

#line 467 /* the line number is part of the binary */
#line 683 /* the line number is part of the binary */
#line 729 /* the line number is part of the binary */

/* a static of ssl3_get_cipher_by_char in the donor; it stays in the game's data */

/* a static of ssl3_get_cipher_by_char in the donor; it stays in the game's data */
extern SSL_CIPHER *D_00720820[SSL3_NUM_CIPHERS];

/* The same for SSL 3 (s3_lib_get_cipher_by_char.c). */
int D_00719264 = 1;

// src: OPENBN ref/sslc-2.1.0/ssl/s3_lib.c ssl3_get_cipher_by_char
SSL_CIPHER *ssl3_get_cipher_by_char(p)
unsigned char *p;
{
    SSL_CIPHER c, *cp = &c, **cpp;
    unsigned long id;
    int i;

    if (D_00719264) {
        D_00719264 = 0;

        for (i = 0; i < (int)SSL3_NUM_CIPHERS; i++) {
            D_00720820[i] = &(ssl3_ciphers[i]);
        }

        qsort((char *)D_00720820, SSL3_NUM_CIPHERS, sizeof(SSL_CIPHER *), FP_ICC ssl_cipher_ptr_id_cmp);
    }

    id = 0x03000000L | ((unsigned long)p[0] << 8L) | (unsigned long)p[1];
    c.id = id;
    cpp = (SSL_CIPHER **)OBJ_bsearch((char *)&cp, (char *)D_00720820, SSL3_NUM_CIPHERS, sizeof(SSL_CIPHER *),
                                     (int (*)())ssl_cipher_ptr_id_cmp);
    if ((cpp == NULL) || !(*cpp)->valid) {
        return (NULL);
    } else {
        return (*cpp);
    }
}
