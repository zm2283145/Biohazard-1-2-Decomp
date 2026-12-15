// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > r_eitem_copy.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_eitem_copy.c). */

#include "rcom/r_eitem.h"
#include "rcom/r_eitems.h"

/*
 * R_EITEM_copy and R_EITEMS_check_list.
 */
/* Copies src into dst with R_EITEM_set (a private copy when src or otherFlags has flag 2), then
 * copies the type, which R_EITEM_set clears. */
// src: OPENBN ref/rcom-1.1.0/r_eitem_copy.c R_EITEM_copy
int R_EITEM_copy(R_EITEM *dst, R_EITEM *src, int otherFlags) {
    int ret;
    int mode;

    if ((src->flags & 2) || (otherFlags & 2)) {
        mode = 2;
    } else {
        mode = 0;
    }

    ret = R_EITEM_set(dst, src->key1, src->key2, src->data, src->length, mode);
    dst->type = src->type;
    return ret;
}

/* Walks a 0-terminated list of type codes and returns the first nonzero result of
 * R_EITEMS_find_item. */
// src: OPENBN ref/rcom-1.1.0/r_eitem_copy.c R_EITEMS_check_list
int R_EITEMS_check_list(void *eitems, int cap, int *typeList) {
    int index = 0;
    int ret;
    R_EITEM *item;

    while (*typeList != 0) {
        ret = R_EITEMS_find_item(eitems, cap, *typeList, &index, &item, 4);
        if (ret != 0) {
            return ret;
        }
        typeList++;
    }
    return 0;
}
