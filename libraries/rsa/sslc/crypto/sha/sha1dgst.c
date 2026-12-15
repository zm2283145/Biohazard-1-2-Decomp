// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > sha > sha1dgst.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (sha1dgst.c).
   SHA-1 set-up: choosing the block function, starting a context and hashing one block. */
/* crypto/sha/sha1dgst.c */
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
#include <string.h>
#undef SHA_0
#define SHA_1
#include "ssl/crypto/sha/sha.h"
#include "ssl/crypto/sha/sha_locl.h"

#define INIT_DATA_h0 (unsigned long)0x67452301L
#define INIT_DATA_h1 (unsigned long)0xefcdab89L
#define INIT_DATA_h2 (unsigned long)0x98badcfeL
#define INIT_DATA_h3 (unsigned long)0x10325476L
#define INIT_DATA_h4 (unsigned long)0xc3d2e1f0L

#define K_00_19 0x5a827999L
#define K_20_39 0x6ed9eba1L
#define K_40_59 0x8f1bbcdcL
#define K_60_79 0xca62c1d6L

#ifndef NOPROTO
#ifdef SHA1_ASM
void sha1_block_x86(SHA_CTX *c, register unsigned long *p, int num);
#define sha1_block sha1_block_x86
#else
void sha1_block(SHA_CTX *c, register unsigned long *p, int num);
#endif
#else
#ifdef SHA1_ASM
void sha1_block_x86();
#define sha1_block sha1_block_x86
#else
void sha1_block();
#endif
#endif

#if defined(L_ENDIAN) && defined(SHA1_ASM)
#define M_c2nl      c2l
#define M_p_c2nl    p_c2l
#define M_c2nl_p    c2l_p
#define M_p_c2nl_p  p_c2l_p
#define M_nl2c      l2c
#else
#define M_c2nl      c2nl
#define M_p_c2nl    p_c2nl
#define M_c2nl_p    c2nl_p
#define M_p_c2nl_p  p_c2nl_p
#define M_nl2c      nl2c
#endif

// src: OPENBN ref/sslc-2.1.0/crypto/sha/sha1dgst.c SHA1_Setup
int SHA1_Setup(c, block)
SHA_CTX *c;
void (*block)();
{
    c->block = block;
    return (0);
}

// src: OPENBN ref/sslc-2.1.0/crypto/sha/sha1dgst.c SHA1_Init
void SHA1_Init(c) SHA_CTX *c;
{
    c->h0 = INIT_DATA_h0;
    c->h1 = INIT_DATA_h1;
    c->h2 = INIT_DATA_h2;
    c->h3 = INIT_DATA_h3;
    c->h4 = INIT_DATA_h4;
    c->Nl = 0;
    c->Nh = 0;
    c->num = 0;
    c->block = sha1_block;
}

// src: OPENBN ref/sslc-2.1.0/crypto/sha/sha1dgst.c SHA1_Transform
void SHA1_Transform(c, b) SHA_CTX *c;
unsigned char *b;
{
    ULONG p[16];
#ifndef B_ENDIAN
    ULONG *q;
    int i;
#endif

#if defined(B_ENDIAN) || defined(L_ENDIAN)
    memcpy(p, b, 64);
#ifdef L_ENDIAN
    q = p;
    for (i = (SHA_LBLOCK / 4); i; i--) {
        Endian_Reverse32(q[0]);
        Endian_Reverse32(q[1]);
        Endian_Reverse32(q[2]);
        Endian_Reverse32(q[3]);
        q += 4;
    }
#endif
#else
    q = p;
    for (i = (SHA_LBLOCK / 4); i; i--) {
        ULONG l;
        c2nl(b, l);
        *(q++) = l;
        c2nl(b, l);
        *(q++) = l;
        c2nl(b, l);
        *(q++) = l;
        c2nl(b, l);
        *(q++) = l;
    }
#endif
    c->block(c, p, 64);
}

#ifndef SHA1_ASM

void sha1_block();
#endif
