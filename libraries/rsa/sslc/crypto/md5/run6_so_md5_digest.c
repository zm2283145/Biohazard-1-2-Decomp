// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > md5 > run6_so_md5_digest.c */
/* NETHTTP.BIN: the digest half of RSA SSL-C 2.1.0's MD5 (md5_dgst.c): update, final, transform and the
   small, table driven block function, written from the game's code. Unlike MD5_Init in md5_dgst.c, these
   are compiled with a 64-bit long. */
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

#ifdef NON_MATCHING /* 2 words differ: the loop counter runs 3 down to 0, the game's 4 down to 1 */
/* Hashes one 64 byte block given as bytes. */
void MD5_Transform(Md5Ctx *c, const unsigned char *bytes) {
    unsigned int block[16];
    unsigned int *out;
    unsigned int word;
    int i;

    out = block;
    for (i = 0; i < 4; i++) {
        word = *bytes++, word |= *bytes++ << 8, word |= *bytes++ << 16, word |= *bytes++ << 24;
        *out++ = word;
        word = *bytes++, word |= *bytes++ << 8, word |= *bytes++ << 16, word |= *bytes++ << 24;
        *out++ = word;
        word = *bytes++, word |= *bytes++ << 8, word |= *bytes++ << 16, word |= *bytes++ << 24;
        *out++ = word;
        word = *bytes++, word |= *bytes++ << 8, word |= *bytes++ << 16, word |= *bytes++ << 24;
        *out++ = word;
    }
    md5_block_small(c, block);
}
#endif

#ifdef NON_MATCHING /* right length, 191 of 221 words differ: register naming; declaration order searched */
#define ROTATE(x, n) (((x) << (n)) | (((x) & 0xffffffff) >> (32 - (n))))

/* The 64 steps of MD5 over one block, with the constants and message order from tables. */
void md5_block_small(Md5Ctx *ctx, unsigned int *block) {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int d;
    unsigned int sum;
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
    aa = a;
    bb = b;
    cc = c;
    dd = d;
    if (D_0071C3A8[0] != *(unsigned char *)D_0071C3A8) {
        for (i = 0; i < 16; i++) {
            word = block[i];
            word = ((word & 0xFF00FF00) >> 8) | ((word & 0x00FF00FF) << 8);
            block[i] = ROTATE(word, 16);
        }
    }
    for (i = 0; i < 16; i++) {
        if ((i & 3) == 0) {
            shift = 7;
        } else {
            shift += 5;
        }
        sum = a + block[i] + ((((c ^ d) & b) ^ d) + D_0071C278[i]);
        sum = ROTATE(sum, shift) + b;
        a = d;
        d = c;
        c = b;
        b = sum;
    }
    for (; i < 32; i++) {
        if ((i & 3) == 0) {
            shift = 5;
            step = 4;
        } else {
            shift += step;
            step++;
        }
        sum = a + block[D_0071C368[i]] + ((((b ^ c) & d) ^ c) + D_0071C278[i]);
        sum = ROTATE(sum, shift) + b;
        a = d;
        d = c;
        c = b;
        b = sum;
    }
    for (; i < 48; i++) {
        if ((i & 3) == 0) {
            shift = 4;
        } else {
            shift += 7;
            if ((i & 1) == 0) {
                shift -= 2;
            }
        }
        sum = a + block[D_0071C368[i]] + ((b ^ c ^ d) + D_0071C278[i]);
        sum = ROTATE(sum, shift) + b;
        a = d;
        d = c;
        c = b;
        b = sum;
    }
    for (; i < 64; i++) {
        if ((i & 3) == 0) {
            shift = 6;
            step = 4;
        } else {
            shift += step;
            step++;
        }
        sum = a + block[D_0071C368[i]] + (((~d | b) ^ c) + D_0071C278[i]);
        sum = ROTATE(sum, shift) + b;
        a = d;
        d = c;
        c = b;
        b = sum;
    }
    ctx->state[0] = a + aa;
    ctx->state[1] = b + bb;
    ctx->state[2] = c + cc;
    ctx->state[3] = d + dd;
}
#endif
