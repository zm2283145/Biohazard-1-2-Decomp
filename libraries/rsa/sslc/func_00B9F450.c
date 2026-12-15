// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00B9F450.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: asn1_GetSequence.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F450.c. */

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

extern int ASN1_get_object(unsigned char **pp, long *plength, int *ptag, int *pclass, long omax);

// src: PES6 src/overlays/https/func_00B9F450.c func_00B9F450
int asn1_GetSequence(ASN1_CTX *c, long *length) {
    unsigned char *q;
    q = c->p;
    c->inf = ASN1_get_object(&c->p, &c->slen, &c->tag, &c->xclass, *length);
    if (c->inf & 0x80) {
        c->error = 6;
        return 0;
    }
    if (c->tag != 16) {
        c->error = 7;
        return 0;
    }
    *length -= c->p - q;
    if (c->max && ((*length) < 0)) {
        c->error = 8;
        return 0;
    }
    if (c->inf == (1 | 0x20)) {
        c->slen = ((*length) + (*c->pp)) - c->p;
    }
    c->eos = 0;
    return 1;
}
