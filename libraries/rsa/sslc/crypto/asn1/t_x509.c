// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > asn1 > t_x509.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (t_x509.c).
   ASN1_UTCTIME_print: prints a certificate time as a date; the only function of t_x509.c this build contains. */

/* crypto/asn1/t_x509.c */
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
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/buffer/buffer.h"
#include "nethttp/sslc-2.1.0/crypto/bn/bn.h"
#ifndef NO_RSA
#include "nethttp/sslc-2.1.0/crypto/rsa/rsa.h"
#endif
#ifndef NO_DSA
#include "nethttp/sslc-2.1.0/crypto/dsa/dsa.h"
#endif
#include "nethttp/sslc-2.1.0/crypto/objects/objects.h"
#include "nethttp/sslc-2.1.0/crypto/x509/x509.h"

/* a static of ASN1_UTCTIME_print in the donor; it stays in the game's data */

const char D_0071F830[] = "%s %2d %02d:%02d:%02d %d GMT";

const char D_0071F850[] = "%c%02d:%02d";

const char D_0071F860[] = "Bad time value";

#ifdef VERSION_F2
extern unsigned char D_0070E7D8[];

extern unsigned char D_0070E7E8[];

extern unsigned char D_0070E7F8[];

extern unsigned char D_0070E808[];

extern unsigned char D_0070E818[];

extern unsigned char D_0070E828[];
#else
extern char D_0071F7D8[];

extern char D_0071F7E8[];

extern char D_0071F7F8[];

extern char D_0071F808[];

extern char D_0071F818[];

extern char D_0071F828[];
#endif

char D_0071F7D0[16] __attribute__((section(".data.D_0071F7D0"))) =
    "Dec\0\0\0\0\0"
    "Nov";

char D_0071F7E0[16] __attribute__((section(".data.D_0071F7E0"))) =
    "Oct\0\0\0\0\0"
    "Sep";

char D_0071F7F0[16] __attribute__((section(".data.D_0071F7F0"))) =
    "Aug\0\0\0\0\0"
    "Jul";

char D_0071F800[16] __attribute__((section(".data.D_0071F800"))) =
    "Jun\0\0\0\0\0"
    "May";

char D_0071F810[16] __attribute__((section(".data.D_0071F810"))) =
    "Apr\0\0\0\0\0"
    "Mar";

char D_0071F820[16] __attribute__((section(".data.D_0071F820"))) =
    "Feb\0\0\0\0\0"
    "Jan";

#ifdef VERSION_F2
char *D_00719A80[12] __attribute__((section(".data.D_00719A80"))) = {
    (char *)D_0070E828, (char *)D_0071F820, (char *)D_0070E818, (char *)D_0071F810, (char *)D_0070E808,
    (char *)D_0071F800, (char *)D_0070E7F8, (char *)D_0071F7F0, (char *)D_0070E7E8, (char *)D_0071F7E0,
    (char *)D_0070E7D8, (char *)D_0071F7D0,
};
#else
char *D_00719A80[12] __attribute__((section(".data.D_00719A80"))) = {
    D_0071F828, (char *)D_0071F820, D_0071F818, (char *)D_0071F810, D_0071F808,
    (char *)D_0071F800, D_0071F7F8, (char *)D_0071F7F0, D_0071F7E8, (char *)D_0071F7E0,
    D_0071F7D8, (char *)D_0071F7D0,
};
#endif

/* SSL-C 2.1.0 build: of this file only ASN1_UTCTIME_print is compiled.
 * X509_print_fp, X509_print, ASN1_STRING_print and X509_NAME_print are not
 * in the binary, and neither are their literals: in .rodata the months of
 * ASN1_UTCTIME_print follow the __FILE__ of x_exten.c directly. */
// src: OPENBN ref/sslc-2.1.0/crypto/asn1/t_x509.c ASN1_UTCTIME_print
int ASN1_UTCTIME_print(bp, tm)
BIO *bp;
ASN1_UTCTIME *tm;
{
    char *v;
    char tzchar = 0;

    int isgmt = 0;
    int i;
    int y = 0, M = 0, d = 0, h = 0, m = 0, s = -1;
    int tzh = 0, tzm = 0;
    int tzstart = 12;

    i = tm->length;
    v = (char *)tm->data;

    if (i < 10) {
        goto err;
    }
    if (v[i - 1] == 'Z') {
        isgmt = 1;
    }
    for (i = 0; i < 10; i++) {
        if ((v[i] > '9') || (v[i] < '0')) {
            goto err;
        }
    }
    y = (v[0] - '0') * 10 + (v[1] - '0');
    if (y < 50) {
        y += 100;
    }
    M = (v[2] - '0') * 10 + (v[3] - '0');
    if ((M > 12) || (M < 1)) {
        goto err;
    }
    d = (v[4] - '0') * 10 + (v[5] - '0');
    h = (v[6] - '0') * 10 + (v[7] - '0');
    m = (v[8] - '0') * 10 + (v[9] - '0');
    if ((v[10] >= '0') && (v[10] <= '9') && (v[11] >= '0') && (v[11] <= '9')) {
        s = (v[10] - '0') * 10 + (v[11] - '0');
    }

    if (!isgmt) {
        if (s == -1) {
            tzstart = 10;
            s = 0;
        }
        tzchar = v[tzstart++];
        tzh = (v[tzstart] - '0') * 10 + (v[tzstart + 1] - '0');
        tzm = (v[tzstart + 2] - '0') * 10 + (v[tzstart + 3] - '0');
    }

    if (BIO_printf(bp, D_0071F830 /* "%s %2d %02d:%02d:%02d %d GMT" */, D_00719A80[M - 1], d, h, m, s, y + 1900) <= 0) {
        return (0);
    }
    if (!isgmt) {
        if (BIO_printf(bp, D_0071F850 /* "%c%02d:%02d" */, tzchar, tzh, tzm) <= 0) {
            return (0);
        }
    }
    return (1);
err:
    BIO_write(bp, D_0071F860 /* "Bad time value" */, 14);
    return (0);
}
