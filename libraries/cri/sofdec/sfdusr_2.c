// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdusr_2.c */
/* CRI Sofdec buffers: closing them, an empty function that DW4 has as sfaoap_InitInf.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdusr.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Closes the buffer part of the library: nothing to do. */
// src: DW4 src/cri/sfdusr.c sfaoap_InitInf
void SFBUF_Finish(void *work) {
}
