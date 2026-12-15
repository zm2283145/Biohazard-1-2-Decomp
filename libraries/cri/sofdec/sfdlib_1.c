// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdlib_1.c */
/* CRI Sofdec library: starting the player and the header parts.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c. */
#define sfd_InitModules sflib_InitSub
#include "cri/sfd_ob.h" /* Outbreak's layout */

void SFPLY_Init(void);

/* Starts the player and the header parts. */
// src: DW4 src/cri/sfdlib.c sfd_InitModules
void sfd_InitModules(void) {
    SFPLY_Init();
    SFHDS_Init();
}
