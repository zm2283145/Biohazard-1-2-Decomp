// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfdset_f2.c */
/* CRI Sofdec player: reading a condition.
   From fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdset.c. */
#define MWSFD_GetCond func_0015FBA0
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/sfd_ob.h" /* Outbreak's layout */

/* Gives a Sofdec condition of a player or, without a player, of the library. */
// src: FZERO src/rel/movie_module/mwsfdset.c fn_12_3A3CC
void MWSFD_GetCond(MwsfdPly *ply, int param, int *out) {
    SFD_GetCond(ply != 0 ? ply->sfd : 0, param, out);
}
