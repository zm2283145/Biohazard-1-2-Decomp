// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdout.c */
/* CRI Sofdec video output element: its server step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdout.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfvom_OutputServer(SfdPly *hn);
void sfvom_ChkTermFlg(SfdPly *hn);
void sfvom_ChkPrepFlg(SfdPly *hn);

/* Video output element: one server step. Nothing when the movie plays no video. */
// src: DW4 src/cri/sfdout.c SFVOM_ExecServer
int SFVOM_ExecServer(SfdPly *hn) {
    int result;

    if (SFSET_GetCond(hn, SFD_COND_VIDEO) == 0) {
        return 0;
    }
    sfvom_ChkTermFlg(hn);
    result = sfvom_OutputServer(hn);
    sfvom_ChkPrepFlg(hn);
    return result;
}

/* Whether the last frame's time has passed; always so without a clock. */
// src: DW4 src/cri/sfdout.c sfvom_IsTerm
int sfvom_IsTerm(SfdPly *hn) {
    if (SFSET_GetCond(hn, SFD_COND_SYNCMODE) == 0) {
        return 1;
    }
    return SFTIM_IsVideoTerm(hn) != 0;
}

/* The video output has nothing to wait for before it is prepared: always 1. */
// src: DW4 src/cri/sfdout.c sfvom_IsPrepEnd
int sfvom_IsPrepEnd(SfdPly *hn) {
    return 1;
}

/* The video output's server step: nothing to do, as the player fetches the frames. */
// src: DW4 src/cri/sfdout.c sfvom_OutputServer
int sfvom_OutputServer(SfdPly *hn) {
    return 0;
}

/* Video output element: nothing to set up. */
// src: DW4 src/cri/sfdout.c SFVOM_Create
int SFVOM_Create(void) {
    return 0;
}
