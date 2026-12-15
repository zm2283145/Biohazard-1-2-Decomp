// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > lent to disc check > bsafe_item_equal.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_item_equal.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_item_equal.c
/*
 * B_ItemEqual: compares two byte strings.
 */

#include "rcom/bsafe.h"


int B_ItemEqual(ITEM *a, ITEM *b)
{
    int result = 0;
    if (a->len == b->len)
        result = (T_memcmp(a->data, b->data, a->len) == 0);
    return result;
}
