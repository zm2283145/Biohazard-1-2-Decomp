// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BB7FF0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: OBJ_add_object.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7FF0.c. */

#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

typedef struct lhash_st LHASH;

extern char *lh_insert(LHASH *lh, char *data);

extern ASN1_OBJECT *OBJ_dup(ASN1_OBJECT *o);

typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;

extern LHASH *added;

extern int init_added();

/* @bug: when OBJ_dup fails, the error path frees the four entries of ao before any has been set (as SSLeay's
   obj_dat.c does). */
// src: PES6 src/overlays/https/func_00BB7FF0.c func_00BB7FF0
int OBJ_add_object(ASN1_OBJECT *obj) {
    ASN1_OBJECT *o;
    ADDED_OBJ *ao[4];
    ADDED_OBJ *aop;
    int i;
    if (added == ((void *)0)) {
        if (!init_added()) {
            return 0;
        }
    }
    if ((o = OBJ_dup(obj)) == ((void *)0)) {
        goto err;
    }
    ao[0] = (void *)0;
    ao[1] = (void *)0;
    ao[2] = (void *)0;
    ao[3] = (void *)0;
    ao[3] = (ADDED_OBJ *)R_malloc(sizeof(ADDED_OBJ));
    if ((o->length != 0) && (obj->data != ((void *)0))) {
        ao[0] = (ADDED_OBJ *)R_malloc(sizeof(ADDED_OBJ));
    }
    if (o->sn != ((void *)0)) {
        ao[1] = (ADDED_OBJ *)R_malloc(sizeof(ADDED_OBJ));
    }
    if (o->ln != ((void *)0)) {
        ao[2] = (ADDED_OBJ *)R_malloc(sizeof(ADDED_OBJ));
    }
    for (i = 0; i <= 3; i++) {
        if (ao[i] != ((void *)0)) {
            ao[i]->type = i;
            ao[i]->obj = o;
            aop = (ADDED_OBJ *)lh_insert(added, (char *)ao[i]);
            if (aop != ((void *)0)) {
                R_free((char *)aop);
            }
        }
    }

    o->flags &= ~((0x01 | 0x04) | 0x08);
    return o->nid;
err:
    for (i = 0; i <= 3; i++) {
        if (ao[i] != ((void *)0)) {
            R_free((char *)ao[i]);
        }
    }

    if (o != ((void *)0)) {
        R_free((char *)o);
    }
    return 0;
}
