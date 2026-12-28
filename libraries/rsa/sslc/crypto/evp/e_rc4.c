// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > crypto > evp > e_rc4.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (e_rc4.c).
   RC4 block processing and EVP_rc4_40, the 40 bit export method. */

/* crypto/evp/e_rc4.c */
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
#ifndef NO_RC4

/* the donor headers' and sources' names for these */
#define r4_40_cipher D_00716908
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/evp/evp_2.h"
#include "ssl/crypto/objects/objects_2.h"
#ifndef NOPROTO

void rc4_cipher(EVP_CIPHER_CTX *ctx, unsigned char *out, unsigned char *in, unsigned int inl);

#else

void rc4_cipher();

#endif

typedef struct {
    unsigned char key[EVP_RC4_KEY_SIZE];
    RC4_KEY ks; /* working key */
} RC4_EX_KEY;

extern EVP_CIPHER r4_40_cipher;

// src: OPENBN ref/sslc-2.1.0/crypto/evp/e_rc4.c rc4_cipher
void rc4_cipher(ctx, out, in, inl) EVP_CIPHER_CTX *ctx;
unsigned char *out;
unsigned char *in;
unsigned int inl;
{
    RC4_EX_KEY *k = (RC4_EX_KEY *)ctx->cipher_data;

    RC4(&(k->ks), inl, in, out);
}

// src: OPENBN ref/sslc-2.1.0/crypto/evp/e_rc4.c EVP_rc4_40
EVP_CIPHER *EVP_rc4_40() {
    return (&r4_40_cipher);
}

#endif

#ifdef VERSION_F2
extern unsigned char rc4_init_key[];
unsigned int __tbl_D_00716908_f2_0[12] __asm__("D_00716908") __attribute__((section(".data.D_00716908"))) = {
    0x00000061U, 0x00000001U, 0x00000005U, 0x00000000U, (unsigned int)&rc4_init_key, (unsigned int)&rc4_cipher,
    0x00000000U, 0x00000418U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
#else
extern unsigned char rc4_init_key[];
unsigned int __tbl_D_00716908_f1_0[12] __asm__("D_00716908") __attribute__((section(".data.D_00716908"))) = {
    0x00000061U, 0x00000001U, 0x00000005U, 0x00000000U, (unsigned int)&rc4_init_key, (unsigned int)&rc4_cipher,
    0x00000000U, 0x00000418U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
#endif
