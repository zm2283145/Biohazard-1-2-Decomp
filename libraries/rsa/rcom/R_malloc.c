// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > R_malloc.c */
/* NETHTTP.BIN: RCOM's R_malloc: allocates memory through the installed hook.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxahx.c. */

extern void *(*D_0071868C)(unsigned int);

// src: DW4 src/cri/adxahx.c ADXB_ExecOneAhx
void *R_malloc(unsigned int size) {
    return D_0071868C(size);
}
