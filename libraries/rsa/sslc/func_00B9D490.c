// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9D490.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: asn1_collate_primative.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9D490.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

extern void *memcpy(void *, const void *, size_t);

typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;

extern int BUF_MEM_grow(BUF_MEM *str, int len);

extern void ASN1_STRING_free(ASN1_STRING *a);

extern int ASN1_check_infinite_end(unsigned char **p, long len);

extern ASN1_STRING *d2i_ASN1_bytes(ASN1_STRING **a, unsigned char **pp, long length, int Ptag, int Pclass);

// src: PES6 src/overlays/https/func_00B9D490.c func_00B9D490
int asn1_collate_primative(ASN1_STRING *a, ASN1_CTX *c) {
    ASN1_STRING *os = (void *)0;
    BUF_MEM b;
    int num;
    b.length = 0;
    b.max = 0;
    b.data = (void *)0;
    if (a == ((void *)0)) {
        c->error = 3 | 32;
        goto err;
    }
    num = 0;
    for (;;) {
        if (c->inf & 1) {
            c->eos = ASN1_check_infinite_end(&c->p, (long)(c->max - c->p));
            if (c->eos) {
                break;
            }
        } else {
            if (c->slen <= 0) {
                break;
            }
        }
        c->q = c->p;
        if (d2i_ASN1_bytes(&os, &c->p, c->max - c->p, c->tag, c->xclass) == ((void *)0)) {
            c->error = 2061;
            goto err;
        }
        if (!BUF_MEM_grow(&b, num + os->length)) {
            c->error = 2055;
            goto err;
        }
        memcpy(&b.data[num], os->data, os->length);
        if (!(c->inf & 1)) {
            c->slen -= c->p - c->q;
        }
        num += os->length;
    }

    if (!asn1_Finish(c)) {
        goto err;
    }
    a->length = num;
    if (a->data != ((void *)0)) {
        R_free((char *)a->data);
    }
    a->data = (unsigned char *)b.data;
    if (os != ((void *)0)) {
        ASN1_STRING_free(os);
    }
    return 1;
err:
    ERR_put_error(13, 103, c->error, (void *)0, 0);

    if (os != ((void *)0)) {
        ASN1_STRING_free(os);
    }
    if (b.data != ((void *)0)) {
        R_free((char *)b.data);
    }
    return 0;
}
