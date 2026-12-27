// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > ssl > ssl_ciph_description.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (ssl_ciph.c).
   SSL_CIPHER_description: one printable line for a cipher suite: protocol, key exchange, authentication, cipher with
   its key bits, MAC and the export mark. */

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
#include <stdio.h>
#include "nethttp/sslc-2.1.0/crypto/objects/objects.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#undef ERR_file_name


extern char D_0071F300[];

extern char D_0071F308[];

extern char D_0071F330[];

extern char D_0071F348[];

extern char D_0071F350[];

extern char D_0071F368[];

extern char D_0071F370[];

extern char D_0071F378[];

extern char D_0071F380[];

extern char D_0071F388[];

extern char D_0071F390[];

extern char D_0071F3C8[];


extern char D_0071F4A8[];


extern char D_0071F4B8[];


extern char D_0071F4C8[];



extern char D_0071F4E8[];


// src: OPENBN ref/sslc-2.1.0/ssl/ssl_ciph.c SSL_CIPHER_description
#line 639

char D_0071F470[48] = "%-23s %s Kx=%-8s Au=%-4s Enc=%-9s Mac=%-4s%s";

char *D_00719944 = (char *)D_0071F470;

char D_0071F4A0[16] = " export";

char D_0071F4C0[16] =
    "DH/RSA\0\0"
    "DH/DSS";

char D_0071F4D0[16] = "Fortezza";

char D_0071F4E0[16] =
    "DSA(%d)\0"
    "None";

char D_0071F4F0[16] = "%s(%d)";

char D_0071F4B0[16] =
    "unknown\0"
    "RSA(%d)";

/* @bug: an export ephemeral Diffie-Hellman suite is described as "DSA(bits)". */
char *SSL_CIPHER_description(cipher, buf, len)
SSL_CIPHER *cipher;
char *buf;
int len;
{
    int export;
    int enckeybits;
    char *ver, *exp;
    char *kx, *au, *enc, *mac;
    unsigned long alg, alg2;
    char encbuf[16];
    char kxbuf[32];

    alg = cipher->algorithms;
    alg2 = cipher->algorithm2;

    export = (alg & SSL_EXP) ? 1 : 0;
    exp = (export) ? D_0071F4A0 /* " export" */ : D_0071F4A8 /* "" */;

    if (alg & SSL_SSLV2) {
        ver = D_0071F308 /* "SSLv2" */;
    } else if (alg & SSL_SSLV3) {
        ver = D_0071F300 /* "SSLv3" */;
    } else {
        ver = D_0071F4B0 /* "unknown" */;
    }

    switch (alg & SSL_MKEY_MASK) {
    case SSL_kRSA:
        if (export) {
            sprintf(kxbuf, D_0071F4B8 /* "RSA(%d)" */, (int)(alg2 & 0xff00));
            kx = kxbuf;
        } else {
            kx = D_0071F330 /* "RSA" */;
        }
        break;
    case SSL_kDHr:
        kx = D_0071F4C0 /* "DH/RSA" */;
        break;
    case SSL_kDHd:
        kx = D_0071F4C8 /* "DH/DSS" */;
        break;
    case SSL_kFZA:
        kx = D_0071F4D0 /* "Fortezza" */;
        break;
    case SSL_kEDH:
        if (export) {
            sprintf(kxbuf, D_0071F4E0 /* "DSA(%d)" */, (int)(alg2 & 0xff00));
            kx = kxbuf;
        } else {
            kx = D_0071F3C8 /* "DH" */;
        }
        break;
    default:
        kx = D_0071F4B0 /* "unknown" */;
    }

    switch (alg & SSL_AUTH_MASK) {
    case SSL_aRSA:
        au = D_0071F330 /* "RSA" */;
        break;
    case SSL_aDSS:
        au = D_0071F390 /* "DSS" */;
        break;
    case SSL_aDH:
        au = D_0071F3C8 /* "DH" */;
        break;
    case SSL_aFZA:
    case SSL_aNULL:
        au = D_0071F4E8 /* "None" */;
        break;
    default:
        au = D_0071F4B0 /* "unknown" */;
        break;
    }

    enckeybits = ((int)(alg2 & 0xff)) * 8;
    switch (alg & SSL_ENC_MASK) {
    case SSL_DES:
        if ((enckeybits == 0) || (enckeybits >= 57)) {
            enckeybits = 56;
        }
        enc = D_0071F388 /* "DES" */;
        break;
    case SSL_3DES:
        if (enckeybits == 0) {
            enckeybits = 168;
        }
        enc = D_0071F380 /* "3DES" */;
        break;
    case SSL_RC4:
        if (enckeybits == 0) {
            enckeybits = 128;
        }
        enc = D_0071F378 /* "RC4" */;
        break;
    case SSL_RC2:
        if (enckeybits == 0) {
            enckeybits = 128;
        }
        enc = D_0071F370 /* "RC2" */;
        break;
    case SSL_IDEA:
        if (enckeybits == 0) {
            enckeybits = 128;
        }
        enc = D_0071F368 /* "IDEA" */;
        break;
    case SSL_eFZA:
        enckeybits = -1;
        enc = D_0071F4D0 /* "Fortezza" */;
        break;
    case SSL_eNULL:
        enckeybits = -1;
        enc = D_0071F4E8 /* "None" */;
        break;
    default:
        enckeybits = -1;
        enc = D_0071F4B0 /* "unknown" */;
        break;
    }
    switch (alg & SSL_MAC_MASK) {
    case SSL_MD5:
        mac = D_0071F350 /* "MD5" */;
        break;
    case SSL_SHA1:
        mac = D_0071F348 /* "SHA1" */;
        break;
    default:
        mac = D_0071F4B0 /* "unknown" */;
        break;
    }

    if (buf == NULL) {
        buf = Malloc(128);
        if (buf == NULL) {
#line 892 /* the line number is part of the binary */
            SSLerr(216, 33);
            return (NULL);
        }
    } else if (len < 128) {
        SSLerr(216, 16);
        return (NULL);
    }

    if (enckeybits <= 0) {
        strcpy(encbuf, enc);
    } else {
        sprintf(encbuf, D_0071F4F0 /* "%s(%d)" */, enc, enckeybits);
    }

    sprintf(buf, D_00719944, cipher->name, ver, kx, au, encbuf, mac, exp);
    return (buf);
}
