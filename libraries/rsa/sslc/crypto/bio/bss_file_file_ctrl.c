// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > bio > bss_file_file_ctrl.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (bss_file.c).
   file_ctrl: the file BIO's control call: seek, tell, flush, and opening a file by flags or by an explicit mode
   string. */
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
#define fseek Libc_Fseek
#define ftell Libc_Ftell
#include <stdio.h>
#include <errno.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bio/bio.h"
#include "ssl/crypto/err/err_2.h"
#if !defined(NO_STDIO)
#ifndef NOPROTO

long MS_CALLBACK file_ctrl(BIO *h, int cmd, long arg1, char *arg2);

int MS_CALLBACK file_free(BIO *data);

#else

long MS_CALLBACK file_ctrl();

int MS_CALLBACK file_free();

#endif

int MS_CALLBACK file_free();

extern struct bio_file_open {
    char *name;
    char *mode;
};

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bss_file.c file_ctrl
#line 229

long MS_CALLBACK file_ctrl(b, cmd, num, ptr)
BIO *b;
int cmd;
long num;
char *ptr;
{
    long ret = 1;
    FILE *fp = (FILE *)b->ptr;
    FILE **fpp;
    char p[4];
    struct bio_file_open *fop = NULL;
    struct bio_file_open fo;

    switch (cmd) {
    case BIO_C_FILE_SEEK:
    case BIO_CTRL_RESET:
        if (fseek(fp, num, 0)) {
            ret = -1;
        }
        break;
    case BIO_CTRL_EOF:
        ret = (long)feof(fp);
        break;
    case BIO_C_FILE_TELL:
    case BIO_CTRL_INFO:
        ret = ftell(fp);
        break;
    case BIO_C_SET_FILE_PTR:
        file_free(b);
        b->shutdown = (num & BIO_CLOSE) ? 1 : 0;
        b->ptr = (char *)ptr;
        b->init = 1;
        break;
    case BIO_C_SET_FILENAME:
        if (num & BIO_FP_APPEND) {
            if (num & BIO_FP_READ) {
                strcpy(p, "a+");
            } else {
                strcpy(p, "a");
            }
        } else if ((num & BIO_FP_READ) && (num & BIO_FP_WRITE)) {
            strcpy(p, "r+");
        } else if (num & BIO_FP_WRITE) {
            strcpy(p, "w");
        } else if (num & BIO_FP_READ) {
            strcpy(p, "r");
        } else {
#line 227 /* the line number is part of the binary */
            BIOerr(BIO_F_FILE_CTRL, BIO_R_BAD_FOPEN_MODE);
            ret = 0;
            break;
        }
        fo.name = ptr;
        fo.mode = p;
        goto do_fopen;
    case BIO_C_RCOM_SET_FILENAME_MODE:
        fop = (struct bio_file_open *)ptr;
        fo.name = fop->name;
        fo.mode = fop->mode;
    do_fopen:
        file_free(b);
        b->shutdown = (num & BIO_CLOSE) ? 1 : 0;
        fp = fopen(fo.name, fo.mode);
        if (fp == NULL) {
#line 259 /* the line number is part of the binary */
            SYSerr(SYS_F_FOPEN, get_last_sys_error());
            ERR_add_error_data(5, "fopen('", fo.name, "','", fo.mode, "')");
#line 262 /* the line number is part of the binary */
            BIOerr(BIO_F_FILE_CTRL, ERR_R_SYS_LIB);
            ret = 0;
            break;
        }
        b->ptr = (char *)fp;
        b->init = 1;
        break;
    case BIO_C_GET_FILE_PTR:
        /* the ptr parameter is actually a FILE ** in this case. */
        if (ptr != NULL) {
            fpp = (FILE **)ptr;
            *fpp = (FILE *)b->ptr;
        }
        break;
    case BIO_CTRL_GET_CLOSE:
        ret = (long)b->shutdown;
        break;
    case BIO_CTRL_SET_CLOSE:
        b->shutdown = (num & BIO_CLOSE) ? 1 : 0;
        break;
    case BIO_CTRL_FLUSH:
        if (fflush((FILE *)b->ptr)) {
            ret = -1;
        }
        break;
    case BIO_CTRL_DUP:
        ret = 1;
        break;

    case BIO_CTRL_WPENDING:
    case BIO_CTRL_PENDING:
    case BIO_CTRL_PUSH:
    case BIO_CTRL_POP:
    default:
        ret = 0;
        break;
    }
    return (ret);
}

#endif /* NO_STDIO */
#endif /* HEADER_BSS_FILE_C */
