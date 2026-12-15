// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_item_equal.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_item_equal.c). */

// src: OPENBN ref/rcom-1.1.0/bsafe_item_equal.c
/*
 * B_ItemEqual: compares two byte strings.
 */

#include "rcom/bsafe.h"

/* Returns 1 when both items have the same length and bytes, else 0. */
int B_ItemEqual(ITEM *a, ITEM *b)
{
    return a->len == b->len && T_memcmp(a->data, b->data, a->len) == 0;
}
