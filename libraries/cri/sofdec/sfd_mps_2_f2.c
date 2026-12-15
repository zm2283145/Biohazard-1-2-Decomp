// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_mps_2_f2.c */
/* CRI Sofdec video part: ending it.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mps.c. */
#define SFMPV_Finish func_0016BFD0

void MPV_Finish(void);

/* Ends the MPEG video library. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26684
int SFMPV_Finish(void) {
    MPV_Finish();
    return 0;
}
