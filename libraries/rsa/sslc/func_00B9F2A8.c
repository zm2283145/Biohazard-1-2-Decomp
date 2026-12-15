// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9F2A8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: asn1_put_length.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F2A8.c. */

// src: PES6 src/overlays/https/func_00B9F2A8.c func_00B9F2A8
void asn1_put_length(unsigned char **pp, int length) {
    unsigned char *p = *pp;
    int i;
    int l;
    if (length <= 127) {
        *(p++) = (unsigned char)length;
    } else {
        l = length;
        for (i = 0; l > 0; i++) {
            l >>= 8;
        }

        *(p++) = i | 0x80;
        l = i;
        while ((i--) > 0) {
            p[i] = length & 0xff;
            length >>= 8;
        }

        p += l;
    }
    *pp = p;
}
