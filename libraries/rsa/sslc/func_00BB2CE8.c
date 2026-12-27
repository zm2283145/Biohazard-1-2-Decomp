// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BB2CE8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_EncodeBlock: base64 of a block, padded with '=' and ended with a zero; returns the character count.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2CE8.c. */

unsigned char D_00716938[65] = {
    0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53,
    0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C,
    0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x30, 0x31, 0x32, 0x33, 0x34,
    0x35, 0x36, 0x37, 0x38, 0x39, 0x2B, 0x2F, 0,
};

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
