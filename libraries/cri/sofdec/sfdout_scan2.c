// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdout_scan2.c */
/* CRI Sofdec video output element: the ended mark and the calls with nothing to do.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdout.c. */
/* likely: SFTRN_SetTermFlg (high; DW4's code) */
#define SFTRN_SetTermFlg Sofdec_set_component_cached_status_word_four_candidate
#ifdef VERSION_F2   /* File 2's names for these */
#define Sofdec_set_component_cached_status_word_four_candidate func_00177920
#endif
#include "cri/sfdply_ob.h" /* Outbreak's layout */

#define SFOUT_SLOT 6

int sfvom_IsTerm(SfdPly *hn);

/* Video output element: nothing to start. */
// src: DW4 src/cri/sfdout.c SFVOM_Init
int SFVOM_Init(void) {
    return 0;
}

/* Video output element: nothing to end. */
// src: DW4 src/cri/sfdout.c SFVOM_Finish
int SFVOM_Finish(void) {
    return 0;
}

/* Marks the video output as ended once its input buffer has ended and sfvom_IsTerm agrees. */
// src: DW4 src/cri/sfdout.c sfvom_ChkTermFlg
void sfvom_ChkTermFlg(SfdPly *hn) {
    if (SFTRN_GetTermFlg(hn, SFOUT_SLOT) != 1 && SFBUF_GetTermFlg(hn, hn->trn[SFOUT_SLOT].bufIn) == 1
        && sfvom_IsTerm(hn) != 0) {
        SFTRN_SetTermFlg(hn, SFOUT_SLOT, 1);
    }
}

/* Video output element: nothing to free. */
// src: DW4 src/cri/sfdout.c SFVOM_Destroy
int SFVOM_Destroy(void) {
    return 0;
}

/* Video output element: nothing to pause. */
// src: DW4 src/cri/sfdout.c SFVOM_Pause
int SFVOM_Pause(void) {
    return 0;
}
