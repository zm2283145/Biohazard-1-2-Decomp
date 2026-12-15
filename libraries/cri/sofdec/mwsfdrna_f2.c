// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfdrna_f2.c */
/* CRI Sofdec player: counts of its pictures.
   From Resident Evil 4's GameCube decomp (adonis-singh/re4, used at the owner's word, PERMISSIONS.md round 4):
   its CRI C, recompiled for the PS2: src/lib/mwsfdrna.c. */
#define MWSFD_GetPlyInf query_movie_decoder_stats_unchecked_adapter
#include "cri/cri_xpt.h"

typedef struct {
    Uint8 pad[0x40];
    void *sfd;      /* 0x40 */
} MWPLY_OBJ;

Sint32 SFD_GetPlyInf(void *sfd, void *inf);

/* Gives the counts of decoded and skipped pictures. */
// src: RE4CRI src/lib/mwsfdrna.c MWSFRNA_GetOutPan
Sint32 MWSFD_GetPlyInf(MWPLY_OBJ *mwply, void *inf) {
    return SFD_GetPlyInf(mwply->sfd, inf);
}
