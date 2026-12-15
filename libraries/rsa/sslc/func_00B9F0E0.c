// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9F0E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: asn1_get_length.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F0E0.c. */

// src: PES6 src/overlays/https/func_00B9F0E0.c func_00B9F0E0
int asn1_get_length(unsigned char **pp, int *inf, long *rl, int max) {
    unsigned char *p = *pp;
    long ret = 0;
    int i;
    if ((max--) < 1) {
        return 0;
    }
    if ((*p) == 0x80) {
        *inf = 1;
        ret = 0;
        p++;
    } else {
        *inf = 0;
        i = (*p) & 0x7f;
        if ((*(p++)) & 0x80) {
            if (i > sizeof(*rl)) {
                return 0;
            }
            if ((max--) == 0) {
                return 0;
            }
            while ((i--) > 0) {
                ret <<= 8L;
                ret |= *(p++);
                if ((max--) == 0) {
                    return 0;
                }
            }

        } else {
            ret = i;
        }
    }
    if (ret < 0) {
        return 0;
    }
    *pp = p;
    *rl = ret;
    return 1;
}
