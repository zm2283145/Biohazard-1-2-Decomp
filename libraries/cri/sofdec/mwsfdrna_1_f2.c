// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfdrna_1_f2.c */
/* CRI Sofdec player: what the movie holds.
   From Resident Evil 4's GameCube decomp (adonis-singh/re4, used at the owner's word, PERMISSIONS.md round 4):
   its CRI C, recompiled for the PS2: src/lib/mwsfdrna.c. */
#define MWSFD_GetMvInf query_movie_decoder_stream_info_unchecked_adapter
#include "cri/cri_xpt.h"

typedef struct {
    Uint8 pad[0x40];
    void *sfd;      /* 0x40 */
} MWPLY_OBJ;

Sint32 SFD_GetMvInf(void *sfd, void *inf);

/* Gives how many audio and video channels the movie has, and the rest of what its header says. */
// src: RE4CRI src/lib/mwsfdrna.c MWSFRNA_GetOutPan
Sint32 MWSFD_GetMvInf(MWPLY_OBJ *mwply, void *inf) {
    return SFD_GetMvInf(mwply->sfd, inf);
}
