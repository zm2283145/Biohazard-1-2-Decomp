// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdtrn_scan.c */
/* CRI Sofdec elements (SFTRN): building a handle's chain of elements and calling them.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdtrn.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sftrn_BuildSystem(SfdPly *hn, SfdTrnConfig *config);
void sftrn_BuildVideo(SfdPly *hn, SfdTrnConfig *config);
void sftrn_BuildAudio(SfdPly *hn, SfdTrnConfig *config);
void sftrn_BuildUsr(SfdPly *hn, SfdTrnConfig *config);
void sftrn_ConnTrnBuf0(SfdPly *hn, int from, int to);
void sftrn_ConnTrnBufV(SfdPly *hn, int from, int to);
void sftrn_ConnTrnBufA(SfdPly *hn, int from, int to);
void sftrn_ConnTrnBufU(SfdPly *hn, int from, int to);
void sftrn_ConnBufTrn(SfdPly *hn, int from, int to);

/* Connects the elements from the supply on, by what comes first: a system stream, video alone, audio alone or user data
   alone. Turns off the parts that are missing; -1 when there is nothing to play. */
// src: DW4 src/cri/sfdtrn.c sftrn_BuildAll
int sftrn_BuildAll(SfdPly *hn, SfdTrnConfig *config) {
    if (config->fns[1] != 0) {
        sftrn_ConnTrnBuf0(hn, 0, 0);
        sftrn_BuildSystem(hn, config);
    } else if (config->fns[2] != 0) {
        sftrn_ConnTrnBuf0(hn, 0, 1);
        sftrn_BuildVideo(hn, config);
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
        hn->cond2[SFD_COND_AUDIO] = 0;
    } else if (config->fns[3] != 0) {
        sftrn_ConnTrnBuf0(hn, 0, 2);
        sftrn_BuildAudio(hn, config);
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
        hn->cond2[SFD_COND_VIDEO] = 0;
    } else if (config->fns[8] != 0) {
        sftrn_ConnTrnBuf0(hn, 0, 7);
        sftrn_BuildUsr(hn, config);
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
        hn->cond2[SFD_COND_AUDIO] = 0;
        hn->cond2[SFD_COND_VIDEO] = 0;
    } else {
        return -1;
    }
    return 0;
}

/* Connects the system part to the video, the audio and the user output, and turns off what is missing. */
// src: DW4 src/cri/sfdtrn.c sftrn_BuildSystem
void sftrn_BuildSystem(SfdPly *hn, SfdTrnConfig *config) {
    sftrn_ConnBufTrn(hn, 0, 1);
    if (config->fns[2] != 0) {
        sftrn_ConnTrnBufV(hn, 1, 1);
        sftrn_BuildVideo(hn, config);
    } else {
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
        hn->cond2[SFD_COND_VIDEO] = 0;
    }
    if (config->fns[3] != 0) {
        sftrn_ConnTrnBufA(hn, 1, 2);
        sftrn_BuildAudio(hn, config);
    } else {
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
        hn->cond2[SFD_COND_AUDIO] = 0;
    }
    if (config->fns[8] != 0) {
        sftrn_ConnTrnBufU(hn, 1, 7);
        sftrn_BuildUsr(hn, config);
    }
}

/* Calls one function of each of a handle's elements, until one fails. */
// src: DW4 src/cri/sfdtrn.c SFTRN_CallTrSetup
int SFTRN_CallTrSetup(void *sfd, int k) {
    SfdPly *hn = sfd;
    int i;
    int r = 0;
    SfdTrnSlot *s = hn->trn;
    for (i = 0; i < 9; i++) {
        SfdTrnFn *t = (s++)->fns;
        if (t == 0) {
            continue;
        }
        r = t[k](hn, 0, 0, 0);
        if (r != 0) {
            break;
        }
    }
    return r;
}

/* Calls one function of one element; 0 when the handle has no such element. */
// src: DW4 src/cri/sfdtrn.c SFTRN_CallTrtTrif
int SFTRN_CallTrtTrif(void *sfd, int index, int k, int a, int b) {
    SfdPly *hn = sfd;
    SfdTrnSlot *slot = &hn->trn[index];
    SfdTrnFn *fns = slot->fns;

    if (fns == 0) {
        return 0;
    }
    return fns[k](hn, a, b, 0);
}
