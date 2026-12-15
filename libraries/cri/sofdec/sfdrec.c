// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec.c */
/* CRI Sofdec seeking (SFSEE): the state of the analysis a seek needs.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Prepares the movie only to read its header and rates. An invalid handle is an error. */
// src: DW4 src/cri/sfdrec.c SFD_StartHeadAnaly
void SFD_StartHeadAnaly(SfdPly *h) {
    if (SFLIB_CheckHn(h) != 0) {
        sfd_ReportError(0, 0xFF000153);
        return;
    }
    SFSET_SetCond(h, 47, 1);
    SFPL2_Standby(h);
}

/* Whether the seek record's analysis has ended. */
// src: DW4 src/cri/sfdrec.c sfsee_IsHeadAnalyEnd
void sfsee_IsHeadAnalyEnd(SfdRec *record, int *running) {
    int state = record->state;

    if (state != 1) {
        state = 0;
    }
    *running = state;
}

/* Whether the audio's rate is still to come; *status says whether the movie has audio. */
// src: DW4 src/cri/sfdrec.c sfsee_IsAudioAnalyzing
int sfsee_IsAudioAnalyzing(SfdPly *hn, SfdRecAudio *rate, int *status) {
    int result;
    if (SFTRN_IsSetup(hn, 3) != 0) {
        result = SFSET_GetCond(hn, SFD_COND_AUDIO);
        if (result == 1) {
            *status = result;
            return rate->valid == 0;
        }
    }
    *status = 0;
    return 0;
}

/* Whether the video's rate is still to come; *status says whether the movie has video. */
// src: DW4 src/cri/sfdrec.c sfsee_IsVideoAnalyzing
int sfsee_IsVideoAnalyzing(SfdPly *hn, SfdRecVideo *rate, int *status) {
    int result;
    if (SFTRN_IsSetup(hn, 2) != 0) {
        result = SFSET_GetCond(hn, SFD_COND_VIDEO);
        if (result == 1) {
            *status = result;
            return rate->valid == 0;
        }
    }
    *status = 0;
    return 0;
}

/* Whether the movie is a system stream. */
// src: DW4 src/cri/sfdrec.c sfsee_IsMpsStream
int sfsee_IsMpsStream(SfdPly *hn) {
    return SFTRN_IsSetup(hn, 1) != 0;
}

/* Would look a time up in a table of positions; the library has no code for it and gives 0. */
// src: DW4 src/cri/sfdrec.c sfsee_SearchTimeToPos
void sfsee_SearchTimeToPos(int delegate, int scale, int divisor, int *out) {
    *out = 0;
}

/* Would look a position up in a table of times; the library has no code for it and gives 0. */
// src: DW4 src/cri/sfdrec.c sfsee_SearchPosToTime
void sfsee_SearchPosToTime(int delegate, int value, int *out, int *out_scale) {
    *out = 0;
    *out_scale = 1000;
}
