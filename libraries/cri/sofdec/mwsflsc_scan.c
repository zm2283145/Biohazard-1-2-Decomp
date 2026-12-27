// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_scan.c */
/* CRI Sofdec player: the switch for linked streams.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

char D_00222038[48] = "E1122642: mwPlyLinkStm: handle is invalid.";

char D_00222068[48] = "E99072101 mwPlyLinkStm: can't link stream";

/* With sw at 1 the next file's stream is joined to the current one; 0 ends that, which linkPrev notes. */
// src: DW4 src/cri/mwsflsc.c mwPlyLinkStm
void mwPlyLinkStm(void *hn, int sw) {
    /* match: typed only after the check; as a typed parameter the switch byte stays in a register past linkPrev. */
    MwsfdPly *ply;
    void *sfd;

    if (MWSFD_IsEnableHndl(hn) == 0) {
        MWSFSVM_Error(D_00222038 /* "E1122642: mwPlyLinkStm: handle is invalid." */);
        return;
    }
    ply = hn;
    sfd = ply->sfd;
    if (ply->linkReq == 1 && sw == 0) {
        ply->linkPrev = 1;
    }
    if (ply->linkReq == 0 && sw == 1 && SFD_SetConcatPlay(sfd) != 0) {
        MWSFSVM_Error(D_00222068 /* "E99072101 mwPlyLinkStm: can't link stream" */);
    }
    ply->linkReq = sw;
}
