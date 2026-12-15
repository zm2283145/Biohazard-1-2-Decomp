// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB76D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   OBJ_NAME_new_index: registers a new name type with its hash, compare and free functions.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB76D0.c. */

#include "http/object_names.h"

extern int strcmp(const char *, const char *);
extern unsigned long lh_strhash(char *c);
extern STACK *sk_new(int (*cmp)());
extern int sk_push(STACK *st, char *data);
extern int D_00716FC4;
extern STACK *names_cmp;
extern STACK *names_hash;
extern STACK *D_00716FD0;

/* @bug: the defaults are pushed the wrong way round, strcmp as the hash and lh_strhash as the compare. SSLeay does
   the same. */
// src: PES6 src/overlays/https/func_00BB76D0.c func_00BB76D0
int OBJ_NAME_new_index(unsigned long (*hash_func)(), int (*cmp_func)(), void (*free_func)()) {
    int ret;
    int i;
    if (D_00716FD0 == ((void *)0)) {
        names_hash = sk_new((void *)0);
        names_cmp = sk_new((void *)0);
        D_00716FD0 = sk_new((void *)0);
    }
    if (((D_00716FD0 == ((void *)0)) || (names_hash == ((void *)0))) || (names_cmp == ((void *)0))) {
        return 0;
    }
    ret = D_00716FC4;
    D_00716FC4++;
    for (i = D_00716FD0->num; i < D_00716FC4; i++) {
        sk_push(names_hash, (char *)strcmp);
        sk_push(names_cmp, (char *)lh_strhash);
        sk_push(D_00716FD0, (void *)0);
    }

    if (hash_func != ((void *)0)) {
        names_hash->data[ret] = (char *)hash_func;
    }
    if (cmp_func != ((void *)0)) {
        names_cmp->data[ret] = (char *)cmp_func;
    }
    if (free_func != ((void *)0)) {
        D_00716FD0->data[ret] = (char *)free_func;
    }
    return ret;
}
