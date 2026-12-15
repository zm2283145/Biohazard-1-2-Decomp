// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9F1A0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_put_object.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F1A0.c. */

extern void asn1_put_length(unsigned char **pp, int length);

// src: PES6 src/overlays/https/func_00B9F1A0.c func_00B9F1A0
void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass) {
    unsigned char *p = *pp;
    int i;
    i = (constructed) ? (0x20) : (0);
    i |= xclass & 0xc0;
    if (tag < 31) {
        *(p++) = i | (tag & 0x1f);
    } else {
        *(p++) = i | 0x1f;
        while (tag > 0x7f) {
            *(p++) = (tag & 0x7f) | 0x80;
            tag >>= 7;
        }

        *(p++) = tag & 0x7f;
    }
    if ((constructed == 2) && (length == 0)) {
        *(p++) = 0x80;
    } else {
        asn1_put_length(&p, length);
    }
    *pp = p;
}
