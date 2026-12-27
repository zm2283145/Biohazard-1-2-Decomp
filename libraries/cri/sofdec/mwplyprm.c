// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm.c */
/* CRI Sofdec player: the input joint, the reload time and the speed as a factor.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

char D_00221468[48] = "E1122624: mwPlyGetInputSj: handle is invalid.";

char D_002214F8[48] = "E211051: mwPlySetFloatSpeed: handle is invalid.";

/* The stream joint the player reads its movie from; 0 for a bad handle. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetInputSj
SfdSj *mwPlyGetInputSj(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221468 /* "E1122624: mwPlyGetInputSj: handle is invalid." */);
        return 0;
    }
    return ply->defSj;
}

/* Sets how much data may be left before reading goes on, as the seconds it lasts at the movie's highest bit rate,
   at most the whole input buffer. */
// src: DW4 src/cri/mwplyprm.c mwPlySetReloadTime
void mwPlySetReloadTime(MwsfdPly *ply, float ratio) {
    int cap = ply->inputBufSize;
    int limit = (float)((ply->cre.maxBps / 16384) << 11) * ratio;

    if (cap < limit) {
        limit = cap;
    }
    MWSFD_SetFlowLimit(ply, limit, cap);
}

extern char D_002214F8[]; /* "E211051: mwPlySetFloatSpeed: handle is invalid." */

/* Sets the playback speed as a factor (1.0 is normal); the stream takes it in thousandths, to the nearest one. */
// src: DW4 src/cri/mwplyprm.c mwPlySetFloatSpeed
void mwPlySetFloatSpeed(MwsfdPly *ply, float speed) {
    void *sfd;
    double rounded;
    int milli;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002214F8);
        return;
    }
    sfd = mwPlyGetSfdHn(ply);
    rounded = speed * 1000.0f + 0.5;
    milli = (int)rounded;
    SFD_SetSpeed(sfd, (milli > rounded) ? milli - 1 : milli);
}
