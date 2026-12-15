// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9F3D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: asn1_Finish.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F3D0.c. */

typedef struct asn1_ctx_st {
    unsigned char *p;
    int eos;
    int error;
    int inf;
    int tag;
    int xclass;
    long slen;
    unsigned char *max;
    unsigned char *q;
    unsigned char **pp;
    int line;
} ASN1_CTX;

extern int ASN1_check_infinite_end(unsigned char **p, long len);

// src: PES6 src/overlays/https/func_00B9F3D0.c func_00B9F3D0
int asn1_Finish(ASN1_CTX *c) {
    if ((c->inf == (1 | 0x20)) && (!c->eos)) {
        if (!ASN1_check_infinite_end(&c->p, c->slen)) {
            c->error = 9;
            return 0;
        }
    }
    if (((c->slen != 0) && (!(c->inf & 1))) || ((c->slen < 0) && (c->inf & 1))) {
        c->error = 8;
        return 0;
    }
    return 1;
}
