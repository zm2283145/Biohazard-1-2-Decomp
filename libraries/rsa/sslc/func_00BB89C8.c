// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BB89C8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   OBJ_dup: a heap copy of a dynamic object with its names and encoding; a static object is returned as it is.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB89C8.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
size_t strlen_call(const char *) __asm__("strlen");

extern void *memcpy(void *, const void *, size_t);

extern size_t strlen_call(const char *);

extern ASN1_OBJECT *ASN1_OBJECT_new(void);

// src: PES6 src/overlays/https/func_00BB89C8.c func_00BB89C8
ASN1_OBJECT *OBJ_dup(ASN1_OBJECT *o) {
    ASN1_OBJECT *r;
    int i;
    if (o == ((void *)0)) {
        return (void *)0;
    }
    if (!(o->flags & 0x01)) {
        return o;
    }
    r = (ASN1_OBJECT *)ASN1_OBJECT_new();
    if (r == ((void *)0)) {
        ERR_put_error(8, 101, 2061, (void *)0, 0);
        return (void *)0;
    }
    r->data = (unsigned char *)R_malloc(o->length);
    if (r->data == ((void *)0)) {
        goto err;
    }
    memcpy(r->data, o->data, o->length);
    r->length = o->length;
    r->nid = o->nid;
    r->ln = (r->sn = (void *)0);
    if (o->ln != ((void *)0)) {
        i = strlen_call(o->ln) + 1;
        r->ln = (char *)R_malloc(i);
        if (r->ln == ((void *)0)) {
            goto err;
        }
        memcpy(r->ln, o->ln, i);
    }
    if (o->sn != ((void *)0)) {
        i = strlen_call(o->sn) + 1;
        r->sn = (char *)R_malloc(i);
        if (r->sn == ((void *)0)) {
            goto err;
        }
        memcpy(r->sn, o->sn, i);
    }
    r->flags = o->flags | ((0x01 | 0x04) | 0x08);
    return r;
err:
    ERR_put_error(8, 101, 1 | 32, (void *)0, 0);

    if (r != ((void *)0)) {
        if (r->ln != ((void *)0)) {
            R_free((char *)r->ln);
        }
        if (r->data != ((void *)0)) {
            R_free((char *)r->data);
        }
        R_free((char *)r);
    }
    return (void *)0;
}
