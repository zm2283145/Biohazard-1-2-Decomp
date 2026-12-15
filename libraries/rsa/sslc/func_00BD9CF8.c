// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD9CF8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   sk_find: the index of an item: by identity without a comparison, else by binary search of the sorted stack.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9CF8.c. */

#include "http/ssleay_091b_types.h"

extern void *Libc_Bsearch(const void *__key, const void *__base, size_t __nmemb, size_t __size,
                          int (*_compar)(const void *, const void *));
extern void qsort(void *__base, size_t __nmemb, size_t __size, int (*_compar)(const void *, const void *));

// src: PES6 src/overlays/https/func_00BD9CF8.c func_00BD9CF8
int sk_find(STACK *st, char *data) {
    char **r;
    int i;
    int (*comp_func)();
    if (st->comp == 0) {
        for (i = 0; i < st->num; i++) {
            if (st->data[i] == data) {
                return i;
            }
        }

        return -1;
    }
    comp_func = (int (*)())st->comp;
    if (!st->sorted) {
        qsort((char *)st->data, st->num, sizeof(char *), (int (*)(const void *, const void *))comp_func);
        st->sorted = 1;
    }
    if (data == 0) {
        return -1;
    }
    r = (char **)Libc_Bsearch(&data, (char *)st->data, st->num, sizeof(char *),
                              (int (*)(const void *, const void *))comp_func);
    if (r == 0) {
        return -1;
    }
    i = (int)(r - st->data);
    for (; i > 0; i--) {
        if ((*st->comp)(&st->data[i - 1], &data) < 0) {
            break;
        }
    }

    return i;
}
