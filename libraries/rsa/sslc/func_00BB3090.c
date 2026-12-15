// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB3090.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: EVP_DecodeBlock.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3090.c. */

extern unsigned char D_00716980[128];

/* @bug: the leading blanks are skipped with the byte read before n is tested, so n <= 0 still reads f[0]. */
// src: PES6 src/overlays/https/func_00BB3090.c func_00BB3090
int EVP_DecodeBlock(unsigned char *t, unsigned char *f, int n) {
    int i;
    int ret = 0;
    int a;
    int b;
    int c;
    int d;
    unsigned long l;
    while ((D_00716980[(*f) & 0x7f] == 0xE0) && (n > 0)) {
        f++;
        n--;
    }

    while ((n > 3) && ((D_00716980[f[n - 1] & 0x7f] | 0x13) == 0xF3)) {
        n--;
    }

    if ((n % 4) != 0) {
        return -1;
    }
    for (i = 0; i < n; i += 4) {
        a = D_00716980[(*(f++)) & 0x7f];
        b = D_00716980[(*(f++)) & 0x7f];
        c = D_00716980[(*(f++)) & 0x7f];
        d = D_00716980[(*(f++)) & 0x7f];
        if ((((a & 0x80) || (b & 0x80)) || (c & 0x80)) || (d & 0x80)) {
            return -1;
        }
        l = (((((unsigned long)a) << 18L) | (((unsigned long)b) << 12L)) | (((unsigned long)c) << 6L)) |
            ((unsigned long)d);
        *(t++) = ((unsigned char)(l >> 16L)) & 0xff;
        *(t++) = ((unsigned char)(l >> 8L)) & 0xff;
        *(t++) = ((unsigned char)l) & 0xff;
        ret += 3;
    }

    return ret;
}
