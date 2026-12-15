// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > R_realloc.c */
/* NETHTTP.BIN: RCOM's R_realloc: resizes a block through the installed hook.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxahx.c. */

extern void *(*D_00718690)(void *, unsigned int);

// src: DW4 src/cri/adxahx.c ADXB_ExecOneAhx
void *R_realloc(void *p, unsigned int size) {
    return D_00718690(p, size);
}
