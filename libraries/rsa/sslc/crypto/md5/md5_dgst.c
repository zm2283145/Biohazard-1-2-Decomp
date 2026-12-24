// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > md5 > md5_dgst.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (md5_dgst.c): MD5 init, update, the small table driven
   block function, final and transform, in the game's order. MD5_Init and MD5_Transform follow the reference
   source; the others are written from the game's code. All are compiled with a 64-bit long. */

/* crypto/md5/md5_dgst.c */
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
#include <string.h>

typedef struct {
    unsigned int state[4];          /* 0x00: the words A, B, C and D */
    unsigned int bitsLow;           /* 0x10: the message length in bits */
    unsigned int bitsHigh;          /* 0x14 */
    unsigned char data[64];         /* 0x18: the bytes not yet hashed */
    int num;                        /* 0x58: how many */
} Md5Ctx;

extern unsigned int D_0071C278[];   /* the 64 round constants */
extern unsigned char D_0071C368[];  /* which message word each step takes */
extern int D_0071C3A8[];            /* 1: its first byte tells the byte order */

void md5_block_small(Md5Ctx *c, unsigned int *block);

/* Starts an MD5 context: the four starting words, no length, no held bytes. */
// src: OPENBN ref/sslc-2.1.0/crypto/md5/md5_dgst.c MD5_Init
void MD5_Init(Md5Ctx *c) {
    c->state[0] = 0x67452301;
    c->state[1] = 0xefcdab89;
    c->state[2] = 0x98badcfe;
    c->state[3] = 0x10325476;
    c->bitsLow = 0;
    c->bitsHigh = 0;
    c->num = 0;
    memset(c->data, 0, 64);
}

/* Hashes `len` more bytes: fills and hashes the held block first, then whole blocks, and keeps the rest. */
void MD5_Update(Md5Ctx *c, const unsigned char *data, unsigned long len) {
    unsigned long bits;
    unsigned char *held;
    int n;

    held = c->data;
    if (len == 0) {
        return;
    }
    bits = (c->bitsLow + (len << 3)) & 0xFFFFFFFFUL;
    if (bits < c->bitsLow) {
        c->bitsHigh++;
    }
    c->bitsHigh += (unsigned int)(len >> 29);
    c->bitsLow = (unsigned int)bits;
    if (c->num != 0) {
        if (c->num + len < 64) {
            memcpy(held + c->num, data, (int)len);
            c->num += (int)len;
            return;
        }
        n = 64 - c->num;
        memcpy(held + c->num, data, n);
        len -= n;
        data += n;
        md5_block_small(c, (unsigned int *)held);
        c->num = 0;
    }
    while (len >= 64) {
        memcpy(held, data, 64);
        md5_block_small(c, (unsigned int *)held);
        data += 64;
        len -= 64;
    }
    c->num = (int)len;
    if (len != 0) {
        memcpy(held, data, c->num);
    }
}

#define ROTATE(a, n) (((a) << (n)) | (((a) & 0xffffffff) >> (32 - (n))))

/* The 64 steps of MD5 over one block, with the constants and message order from tables. The four values turn
   through a 64-bit temporary (SSLeay's ULONG), which is why each step ends by cutting the new b back to 32 bits. */
// src: BEHAVIOUR body: SSL-C's small MD5 block function is not in the reference sources; written from the game's code
void md5_block_small(Md5Ctx *ctx, unsigned int *block) {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int d;
    unsigned long t;
    unsigned int aa;
    unsigned int bb;
    unsigned int cc;
    unsigned int dd;
    unsigned long word;
    int shift = 0;
    int step = 0;
    int i;

    a = ctx->state[0];
    b = ctx->state[1];
    c = ctx->state[2];
    d = ctx->state[3];
    if (D_0071C3A8[0] != *(unsigned char *)D_0071C3A8) {
        for (i = 0; i < 16; i++) {
            word = block[i];
            word = ((word & 0xFF00FF00) >> 8) | ((word & 0x00FF00FF) << 8);
            block[i] = ROTATE(word, 16);
        }
    }
    aa = ctx->state[0];
    bb = ctx->state[1];
    cc = ctx->state[2];
    dd = ctx->state[3];
    for (i = 0; i < 16; i++) {
        if ((i & 3) == 0) {
            shift = 7;
        } else {
            shift += 5;
        }
        a += block[i] + ((((c ^ d) & b) ^ d) + D_0071C278[i]);
        a = ROTATE(a, shift);
        a += b;
        t = a;
        a = d;
        d = c;
        c = b;
        b = t;
    }
    for (i = 16; i < 32; i++) {
        if ((i & 3) == 0) {
            shift = 5;
            step = 4;
        } else {
            shift += step;
            step++;
        }
        a += block[D_0071C368[i]] + ((((b ^ c) & d) ^ c) + D_0071C278[i]);
        a = ROTATE(a, shift);
        a += b;
        t = a;
        a = d;
        d = c;
        c = b;
        b = t;
    }
    for (i = 32; i < 48; i++) {
        if ((i & 3) == 0) {
            shift = 4;
        } else {
            shift += 7;
            if ((i & 1) == 0) {
                shift -= 2;
            }
        }
        a += block[D_0071C368[i]] + ((b ^ c ^ d) + D_0071C278[i]);
        a = ROTATE(a, shift);
        a += b;
        t = a;
        a = d;
        d = c;
        c = b;
        b = t;
    }
    for (i = 48; i < 64; i++) {
        if ((i & 3) == 0) {
            shift = 6;
            step = 4;
        } else {
            shift += step;
            step++;
        }
        a += block[D_0071C368[i]] + (((~d | b) ^ c) + D_0071C278[i]);
        a = ROTATE(a, shift);
        a += b;
        t = a;
        a = d;
        d = c;
        c = b;
        b = t;
    }
    a += aa;
    b += bb;
    c += cc;
    d += dd;
    ctx->state[0] = a;
    ctx->state[1] = b;
    ctx->state[2] = c;
    ctx->state[3] = d;
}

#define PUT_WORD(word, out)                                     \
    (*((out)++) = (unsigned char)(((word)) & 0xff),             \
     *((out)++) = (unsigned char)(((word) >> 8) & 0xff),        \
     *((out)++) = (unsigned char)(((word) >> 16) & 0xff),       \
     *((out)++) = (unsigned char)(((word) >> 24) & 0xff))

/* Pads the message, appends its length in bits, writes the 16 byte digest to md and empties the buffer. */
void MD5_Final(unsigned char *md, Md5Ctx *c) {
    unsigned char *p;
    unsigned int word;
    int i;

    p = c->data;
    i = c->num;
    p[i] = 0x80;
    i++;
    if (c->num >= 56) {
        for (; i < 64; i++) {
            p[i] = 0;
        }
        md5_block_small(c, (unsigned int *)p);
        i = 0;
    }
    memset(p + i, 0, 56 - i);
    word = c->bitsLow;
    p[56] = word;
    p[57] = word >> 8;
    p[58] = word >> 16;
    p[59] = word >> 24;
    word = c->bitsHigh;
    p[60] = word;
    p[61] = word >> 8;
    p[62] = word >> 16;
    p[63] = word >> 24;
    md5_block_small(c, (unsigned int *)p);
    p = md;
    word = c->state[0];
    PUT_WORD(word, p);
    word = c->state[1];
    PUT_WORD(word, p);
    word = c->state[2];
    PUT_WORD(word, p);
    word = c->state[3];
    PUT_WORD(word, p);
    c->num = 0;
}

#define c2l(c, l)                                   \
    (l = ((unsigned int)(*((c)++))),                \
     l |= (((unsigned int)(*((c)++))) << 8),        \
     l |= (((unsigned int)(*((c)++))) << 16),       \
     l |= (((unsigned int)(*((c)++))) << 24))

/* Hashes one 64 byte block given as bytes. */
// src: OPENBN ref/sslc-2.1.0/crypto/md5/md5_dgst.c MD5_Transform
void MD5_Transform(Md5Ctx *c, const unsigned char *b) {
    unsigned int p[16];
    unsigned int *q;
    int i;
    /* match: two locals that nothing uses (lead ruling 2026-12-23, proven padding temporaries). The compiler's
       loop-pass dump (-dL) shows why: which byte is read through the old pointer depends on how many temporaries
       the function has made before that pass. The reference text makes 118 and reads byte 15 that way (10 words
       differ); the game's code, which reads byte 13, needs 120. What the original's two were is not known. */
    int unused0;
    int unused1;

    q = p;
    for (i = 4; i; i--) {
        unsigned int l;
        c2l(b, l);
        *(q++) = l;
        c2l(b, l);
        *(q++) = l;
        c2l(b, l);
        *(q++) = l;
        c2l(b, l);
        *(q++) = l;
    }
    md5_block_small(c, p);
}
