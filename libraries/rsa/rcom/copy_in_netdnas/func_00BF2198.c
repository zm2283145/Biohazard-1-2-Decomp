// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BF2198.c */
/* netdnas: sets a multiprecision integer's length from its highest nonzero word at or below the given one. */

#include "rcom/netdnas_bsafe.h"

// src: PES6 src/overlays/https/func_00BF2198.c func_00BF2198
s32 CMP_RecomputeLength(s32 top, CMPInt *x) {
    while (!x->value[top] && top > 0) {
        --top;
    }
    x->length = top + 1;
    return 0;
}
