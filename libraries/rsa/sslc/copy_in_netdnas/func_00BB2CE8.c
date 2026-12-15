// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BB2CE8.c */
/* netdnas: base64-encodes a block, four characters for every three bytes with '=' padding, and ends it with a zero.
   Returns the number of characters. RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2CE8.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define D_00756010 f2_D_00741E10
#endif


/* "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/" */
extern unsigned char D_00756010[65];

/* likely: EVP_EncodeBlock (high; SSLeay's encode.c function with its alphabet in D_00756010) */
// src: PES6 src/overlays/https/func_00BB2CE8.c func_00BB2CE8
int func_006E31B0(unsigned char *t, unsigned char *f, int dlen) {
    int i;
    int ret = 0;
    unsigned long l;
    for (i = dlen; i > 0; i -= 3) {
        if (i >= 3) {
            l = ((((unsigned long)f[0]) << 16L) | (((unsigned long)f[1]) << 8L)) | f[2];
            *(t++) = D_00756010[(l >> 18L) & 0x3f];
            *(t++) = D_00756010[(l >> 12L) & 0x3f];
            *(t++) = D_00756010[(l >> 6L) & 0x3f];
            *(t++) = D_00756010[l & 0x3f];
        } else {
            l = ((unsigned long)f[0]) << 16L;
            if (i == 2) {
                l |= ((unsigned long)f[1]) << 8L;
            }
            *(t++) = D_00756010[(l >> 18L) & 0x3f];
            *(t++) = D_00756010[(l >> 12L) & 0x3f];
            *(t++) = (i == 1) ? ('=') : (D_00756010[(l >> 6L) & 0x3f]);
            *(t++) = '=';
        }
        ret += 4;
        f += 3;
    }

    *t = '\0';
    return ret;
}
