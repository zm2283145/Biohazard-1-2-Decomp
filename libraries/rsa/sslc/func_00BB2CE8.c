// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB2CE8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_EncodeBlock: base64 of a block, padded with '=' and ended with a zero; returns the character count.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2CE8.c. */

extern unsigned char D_00716938[65];

// src: PES6 src/overlays/https/func_00BB2CE8.c func_00BB2CE8
int EVP_EncodeBlock(unsigned char *t, unsigned char *f, int dlen) {
    int i;
    int ret = 0;
    unsigned long l;
    for (i = dlen; i > 0; i -= 3) {
        if (i >= 3) {
            l = ((((unsigned long)f[0]) << 16L) | (((unsigned long)f[1]) << 8L)) | f[2];
            *(t++) = D_00716938[(l >> 18L) & 0x3f];
            *(t++) = D_00716938[(l >> 12L) & 0x3f];
            *(t++) = D_00716938[(l >> 6L) & 0x3f];
            *(t++) = D_00716938[l & 0x3f];
        } else {
            l = ((unsigned long)f[0]) << 16L;
            if (i == 2) {
                l |= ((unsigned long)f[1]) << 8L;
            }
            *(t++) = D_00716938[(l >> 18L) & 0x3f];
            *(t++) = D_00716938[(l >> 12L) & 0x3f];
            *(t++) = (i == 1) ? ('=') : (D_00716938[(l >> 6L) & 0x3f]);
            *(t++) = '=';
        }
        ret += 4;
        f += 3;
    }

    *t = '\0';
    return ret;
}
