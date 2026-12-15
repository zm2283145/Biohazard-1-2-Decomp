// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdainf_scan.c */
/* CRI Sofdec user output element: where its outputs go.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdainf.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

#define SFAINF_SLOT 8

void sfuo_SetUoch(SfainfOut *out, int kind, void *sj, void *buf, int size);

/* Sends a user output of the movie to a stream joint (kind), with a function (buf) called after each put with the
   caller's value (size). An invalid handle, or a movie without user data, is an error. */
// src: DW4 src/cri/sfdainf.c SFD_SetSystemUsrSj
int SFD_SetSystemUsrSj(SfdPly *hn, int index, int kind, void *buf, int size) {
    SfdTrnSlot *trn;
    int from;
    SfainfOut *out;
    SfainfList *list;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000192);
    }
    trn = &hn->trn[SFAINF_SLOT];
    from = trn->bufIn;
    list = trn->hn.uo;
    if (from == SFD_BUF_NONE) {
        return sfd_ReportError(hn, 0xFF000602);
    }
    out = &list->out[index];
    sfuo_SetUoch(out, kind, 0, buf, size);
    SFBUF_SetUoch(hn, from, index, out);
    return 0;
}

/* Sends a user output of the movie to a stream joint (kind), with a function (sj) called after each put with the
   handle. An invalid handle, or a movie without user data, is an error. */
// src: DW4 src/cri/sfdainf.c SFD_SetUsrSj
int SFD_SetUsrSj(void *sfd, int index, int kind, void *sj) {
    SfdPly *hn = sfd;
    SfdTrnSlot *trn = &hn->trn[SFAINF_SLOT];
    int from;
    SfainfOut *out;
    SfainfList *list;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000191);
    }
    from = trn->bufIn;
    list = trn->hn.uo;
    if (from == SFD_BUF_NONE) {
        return sfd_ReportError(hn, 0xFF000602);
    }
    out = &list->out[index];
    sfuo_SetUoch(out, kind, sj, 0, 0);
    SFBUF_SetUoch(hn, from, index, out);
    return 0;
}
