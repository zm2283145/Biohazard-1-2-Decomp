// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdtrn.c */
/* CRI Sofdec elements (SFTRN): starting, ending and connecting them.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdtrn.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sftrn_CallTrEntry(SfdTrnModules *modules, int k);
void sftrn_InitTrData(SfdTrnSlot *slot, SfdTrnFn *fns);
int sftrn_BuildAll(SfdPly *hn, SfdTrnConfig *config);
void sftrn_ConnTrnBuf0(SfdPly *hn, int from, int to);
void sftrn_ConnTrnBuf(SfdPly *hn, int from, int slot, int to);
void sftrn_ConnBufTrn(SfdPly *hn, int from, int to);

/* Keeps the list of elements and starts each. */
// src: DW4 src/cri/sfdtrn.c SFTRN_Init
int SFTRN_Init(SfdTrnModules *dst, SfdTrnModules *src) {
    *dst = *src;
    return sftrn_CallTrEntry(src, 0);
}

/* Ends each element. */
// src: DW4 src/cri/sfdtrn.c SFTRN_Finish
int SFTRN_Finish(SfdTrnModules *modules) {
    return sftrn_CallTrEntry(modules, 1);
}

/* Calls one function of each element of the library, until one fails. */
// src: DW4 src/cri/sfdtrn.c sftrn_CallTrEntry
int sftrn_CallTrEntry(SfdTrnModules *modules, int k) {
    SfdTrnFn **tbl = modules->fns;
    int i;
    int r = 0;
    for (i = 0; i < 15; i++) {
        SfdTrnFn *t = *tbl++;
        if (t == 0) {
            break;
        }
        r = t[k](0, 0, 0, 0);
        if (r != 0) {
            break;
        }
    }
    return r;
}

/* Gives a handle its elements and connects them. An impossible set of elements is an error. */
// src: DW4 src/cri/sfdtrn.c SFTRN_InitHn
void SFTRN_InitHn(void *sfd, SfdTrnSlot *s, SfdCrePrm *prm, int arg) {
    SfdPly *hn = sfd;
    SfdTrnConfig *config = prm->trnConfig;
    int i;
    for (i = 0; i < 9; i++) {
        s[i].hn.obj = 0;
        sftrn_InitTrData(&s[i], config->fns[i]);
    }
    if (sftrn_BuildAll(hn, config) != 0) {
        sfd_ReportError(hn, 0xFF000302);
    }
}

/* Clears an element's place in the handle: no buffers connected. */
// src: DW4 src/cri/sfdtrn.c sftrn_InitTrData
void sftrn_InitTrData(SfdTrnSlot *slot, SfdTrnFn *fns) {
    int i;
    slot->termFlg = 0;
    slot->prepFlg = 0;
    slot->fns = fns;
    slot->bufIn = 8;
    for (i = 2; i >= 0; i--) {
        slot->bufOut[i] = 8;
    }
    slot->readTot = -1;
}

/* Connects the video decoder to its output, through a further element when there is one. */
// src: DW4 src/cri/sfdtrn.c sftrn_BuildVideo
void sftrn_BuildVideo(SfdPly *hn, SfdTrnConfig *config) {
    sftrn_ConnBufTrn(hn, 1, 2);
    sftrn_ConnTrnBuf0(hn, 2, 3);
    if (config->fns[4] != 0) {
        sftrn_ConnBufTrn(hn, 3, 4);
        sftrn_ConnTrnBuf0(hn, 4, 5);
        sftrn_ConnBufTrn(hn, 5, 6);
        return;
    }
    sftrn_ConnBufTrn(hn, 3, 6);
}

/* Connects the audio decoder to its output, through a further element when there is one. */
// src: DW4 src/cri/sfdtrn.c sftrn_BuildAudio
void sftrn_BuildAudio(SfdPly *hn, SfdTrnConfig *config) {
    sftrn_ConnBufTrn(hn, 2, 3);
    sftrn_ConnTrnBuf0(hn, 3, 4);
    if (config->fns[5] != 0) {
        sftrn_ConnBufTrn(hn, 4, 5);
        sftrn_ConnTrnBuf0(hn, 5, 6);
        sftrn_ConnBufTrn(hn, 6, 7);
        return;
    }
    sftrn_ConnBufTrn(hn, 4, 7);
}

/* Connects the user output. */
// src: DW4 src/cri/sfdtrn.c sftrn_BuildUsr
void sftrn_BuildUsr(SfdPly *hn, SfdTrnConfig *config) {
    sftrn_ConnBufTrn(hn, 7, 8);
}

/* Connects an element's only output to a buffer. */
// src: DW4 src/cri/sfdtrn.c sftrn_ConnTrnBuf0
void sftrn_ConnTrnBuf0(SfdPly *hn, int from, int to) {
    sftrn_ConnTrnBuf(hn, from, 0, to);
}

/* Connects the system part's video output to a buffer. */
// src: DW4 src/cri/sfdtrn.c sftrn_ConnTrnBufV
void sftrn_ConnTrnBufV(SfdPly *hn, int from, int to) {
    sftrn_ConnTrnBuf(hn, from, 0, to);
}

/* Connects the system part's audio output to a buffer. */
// src: DW4 src/cri/sfdtrn.c sftrn_ConnTrnBufA
void sftrn_ConnTrnBufA(SfdPly *hn, int from, int to) {
    sftrn_ConnTrnBuf(hn, from, 1, to);
}

/* Connects the system part's user data output to a buffer. */
// src: DW4 src/cri/sfdtrn.c sftrn_ConnTrnBufU
void sftrn_ConnTrnBufU(SfdPly *hn, int from, int to) {
    sftrn_ConnTrnBuf(hn, from, 2, to);
}
