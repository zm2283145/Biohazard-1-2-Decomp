// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BD65F0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   SHA1_Final: pads the message, appends its bit length and writes the 20-byte digest.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD65F0.c. */

typedef struct SHAstate_st {
    unsigned long h0;
    unsigned long h1;
    unsigned long h2;
    unsigned long h3;
    unsigned long h4;
    unsigned long Nl;
    unsigned long Nh;
    unsigned long data[16];
    int num;
    void (*block)(struct SHAstate_st *, unsigned long *, int);
} SHA_CTX;

// src: PES6 src/overlays/https/func_00BD65F0.c func_00BD65F0
void SHA1_Final(unsigned char *md, SHA_CTX *c) {
    register int i;
    register int j;
    register unsigned long l;
    register unsigned long *p;
    extern unsigned char D_00719348[4];
    unsigned char *cp = D_00719348;
    p = c->data;
    j = c->num;
    i = j >> 2;
    l = p[i];
    {
        switch (j & 0x03) {
        case 0:
            l = ((unsigned long)(*(cp++))) << 24;

        case 1:
            l |= ((unsigned long)(*(cp++))) << 16;

        case 2:
            l |= ((unsigned long)(*(cp++))) << 8;

        case 3:
            l |= (unsigned long)(*(cp++));
        }
    }

    p[i] = l;
    i++;
    if (c->num >= 56) {
        for (; i < 16; i++) {
            p[i] = 0;
        }

        c->block(c, p, 64);
        i = 0;
    }
    for (; i < (16 - 2); i++) {
        p[i] = 0;
    }

    p[16 - 2] = c->Nh;
    p[16 - 1] = c->Nl;
    c->block(c, p, 64);
    cp = md;
    l = c->h0;
    *(cp++) = (unsigned char)((l >> 24) & 0xff), *(cp++) = (unsigned char)((l >> 16) & 0xff),
    *(cp++) = (unsigned char)((l >> 8) & 0xff), *(cp++) = (unsigned char)(l & 0xff);
    l = c->h1;
    *(cp++) = (unsigned char)((l >> 24) & 0xff), *(cp++) = (unsigned char)((l >> 16) & 0xff),
    *(cp++) = (unsigned char)((l >> 8) & 0xff), *(cp++) = (unsigned char)(l & 0xff);
    l = c->h2;
    *(cp++) = (unsigned char)((l >> 24) & 0xff), *(cp++) = (unsigned char)((l >> 16) & 0xff),
    *(cp++) = (unsigned char)((l >> 8) & 0xff), *(cp++) = (unsigned char)(l & 0xff);
    l = c->h3;
    *(cp++) = (unsigned char)((l >> 24) & 0xff), *(cp++) = (unsigned char)((l >> 16) & 0xff),
    *(cp++) = (unsigned char)((l >> 8) & 0xff), *(cp++) = (unsigned char)(l & 0xff);
    l = c->h4;
    *(cp++) = (unsigned char)((l >> 24) & 0xff), *(cp++) = (unsigned char)((l >> 16) & 0xff),
    *(cp++) = (unsigned char)((l >> 8) & 0xff), *(cp++) = (unsigned char)(l & 0xff);
    c->num = 0;
}

unsigned int D_00719348[2] = {
    0x00000080U, 0x00000000U,
};
