// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_alp.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfx_alp.c. */
#define fn_12_3B65C CFT_MakeArgb8888Alp3Tbl
#include "cri/types_3.h"
#include "cri/sfx_2.h"

void fn_12_3B65C(void *table);

// src: FZERO src/rel/movie_module/sfx_alp.c fn_12_34E4
void SFXA_MakeAlp3Tbl(SFXAObject *object, void *unused, void *table) {
    fn_12_3B65C(table);
}
