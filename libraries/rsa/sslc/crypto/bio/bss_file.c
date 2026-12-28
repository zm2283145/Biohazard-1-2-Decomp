// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > crypto > bio > bss_file.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (bss_file.c).
   SSL-C's BIO_open_file, the file BIO's constructor and the getter listed as BN_get_default_exp_table. */
/* 03-Dec-1997 rdenny@dc3.com Fix bug preventing use of stdin/stdout with binary data (e.g. asn1parse -inform DER <
   xxx) under Windows */

/* crypto/bio/bss_file.c */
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
#ifndef HEADER_BSS_FILE_C
#define HEADER_BSS_FILE_C

/* the donor headers' and sources' names for these */
#include <stdio.h>
#include <errno.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bio/bio.h"
#include "ssl/crypto/err/err_2.h"
#if !defined(NO_STDIO)
#ifndef NOPROTO

int MS_CALLBACK file_new(BIO *h);

#else

int MS_CALLBACK file_new();

#endif

extern BIO_METHOD D_0071B500;

/* SSL-C: BIO_new_file goes through BIO_open_file, which uses BIO_ctrl command 136. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bss_file.c BIO_open_file
int BIO_open_file(bio, filename, mode)
BIO *bio;
char *filename;
char *mode;
{
    struct {
        char *filename;
        char *mode;
    } args;
    int ret = -1;

    args.filename = filename;
    args.mode = mode;
    if (BIO_ctrl(bio, 136, 1, (char *)&args)) {
        ret = 1;
    }
    return (ret);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bss_file.c BIO_s_file
BIO_METHOD *BN_get_default_exp_table() {
    return (&D_0071B500);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bss_file.c file_new
int MS_CALLBACK file_new(bi)
BIO *bi;
{
    bi->init = 0;
    bi->num = 0;
    bi->ptr = NULL;
    return (1);
}

#endif /* NO_STDIO */
#endif /* HEADER_BSS_FILE_C */

#ifdef VERSION_F2
unsigned int __tbl_D_0071B500_f2_0[4] __asm__("D_0071B500") __attribute__((section(".data.D_0071B500"))) = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
#else
unsigned int __tbl_D_0071B500_f1_0[4] __asm__("D_0071B500") __attribute__((section(".data.D_0071B500"))) = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
#endif
