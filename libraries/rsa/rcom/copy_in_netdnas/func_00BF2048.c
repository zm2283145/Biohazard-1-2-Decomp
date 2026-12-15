// cc: ee-gcc2.96 -O2
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BF2048.c */
/* netdnas: shifts a multiprecision integer right by whole words; an emptied value becomes one zero word. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BF2048.c func_00BF2048
s32 CMP_ShiftRightByCMPWords(s32 count, CMPInt *x) {
    x->length -= count;
    if (x->length > 0) {
        T_memmove(x->value, x->value + count, x->length * 8);
        return 0;
    }
    x->length = 1;
    x->value[0] = 0;
    return 0;
}
