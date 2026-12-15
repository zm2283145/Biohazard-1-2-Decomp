// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > r_eitem_items.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_eitem_items.c).
   R_EITEMS_add_item and the growth of an item list. */

#include "rcom/r_eitem.h"
#include "rcom/r_eitems.h"
#include "rcom/r_com.h"

/*
 * R_EITEMS_add_item and the growing of an item list.
 */
/* Grows the items array to n entries. Returns 1 when the allocation fails, 0 otherwise (also when
 * there is nothing to do: n not above count, or not positive). */
// src: OPENBN ref/rcom-1.1.0/r_eitem_items.c R_EITEMS_resize
#line 13

int r_eitems_expand(R_EITEMS *eitems, int n) {
    void *p;

    if (eitems->capacity >= n || n <= 0) {
        return 0;
    }

    if (eitems->items == 0) {
        p = R_malloc(n * 4);
    } else {
        p = R_realloc((char *)eitems->items, n * 4, eitems->capacity * 4);
    }
    if (p == 0) {
        return 1;
    }
    eitems->items = (R_EITEM **)p;
    eitems->capacity = n;
    return 0;
}

// src: OPENBN ref/rcom-1.1.0/r_eitem_items.c R_EITEMS_add_item
int R_EITEMS_add_item(R_EITEMS *eitems, R_EITEM *item, int flags) {
    int ret;
    R_EITEM *ni;

    if (flags & 0x10) {
        R_EITEMS_delete(eitems, item->key1, item->key2, 0);
    }
    if (eitems->capacity <= eitems->count) {
        if ((ret = r_eitems_expand(eitems, eitems->count + 4)) != 0) {
            return ret;
        }
    }
    if (!(flags & 8)) {
        if ((ni = R_EITEM_new()) == 0) {
            return 1;
        }
        if ((ret = R_EITEM_copy(ni, item, flags)) != 0) {
            return ret;
        }
        item = ni;
    }
    eitems->items[eitems->count++] = item;
    return 0;
}
