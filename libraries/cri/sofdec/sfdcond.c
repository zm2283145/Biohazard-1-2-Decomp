// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdcond.c */
/* CRI Sofdec: a handle's state, conditions and information.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdcond.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfset_SetCondAll(int index, int value);
void sfset_SetUsrCond(SfdPly *hn, int index, int value);
void SFSET_GetTrHn(SfdPly *hn, int index, int *out);

/* The state of the library: 0 no handle in use, 1 one is playing, 2 all have ended or failed. */
// src: DW4 src/cri/sfdcond.c SFD_GetSvrStat
int SFD_GetSvrStat(void) {
    return SFPLY_DecideSvrStat();
}

/* The state of a handle. An invalid handle is reported, then read all the same. */
// src: DW4 src/cri/sfdcond.c SFD_GetHnStat
int SFD_GetHnStat(void *sfd) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        sfd_ReportError(0, 0xFF000111);
    }
    return hn->stat;
}

/* Sets a condition of one handle, or without a handle of every one and of those made later. An invalid handle is an
   error. */
// src: DW4 src/cri/sfdcond.c SFD_SetCond
int SFD_SetCond(void *sfd, int index, int value) {
    SfdPly *hn = sfd;
    if (hn == 0) {
        sfset_SetCondAll(index, value);
        sfd_lib.cond[index] = value;
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return sfd_ReportError(0, 0xFF000112);
        }
        SFSET_SetCond(hn, index, value);
        sfset_SetUsrCond(hn, index, value);
    }
    return 0;
}

/* Sets a condition of every handle. */
// src: DW4 src/cri/sfdcond.c sfset_SetCondAll
void sfset_SetCondAll(int index, int value) {
    SfdPly **slots = sfd_lib.hn;
    int i;
    for (i = 0; i < 8; i++) {
        if (slots[i] != 0) {
            SFSET_SetCond(slots[i], index, value);
        }
    }
}

/* Whether a condition can take a value: audio and video can only be turned on when the handle has the element for
   them. */
// src: DW4 src/cri/sfdcond.c sfset_IsCondValid
int sfset_IsCondValid(SfdPly *hn, int index, int value) {
    if (index == SFD_COND_AUDIO && value == 1 && SFTRN_IsSetup(hn, 3) == 0) {
        return 0;
    }
    if (index == SFD_COND_VIDEO && value == 1 && SFTRN_IsSetup(hn, 2) == 0) {
        return 0;
    }
    return 1;
}

/* Reads a condition of a handle, or without one the value new handles get. An invalid handle is an error. */
// src: DW4 src/cri/sfdcond.c SFD_GetCond
int SFD_GetCond(void *sfd, int index, int *out) {
    SfdPly *hn = sfd;
    if (hn == 0) {
        *out = sfd_lib.cond[index];
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return sfd_ReportError(0, 0xFF000113);
        }
        *out = SFSET_GetCond(hn, index);
    }
    return 0;
}

/* What is known about the movie. An invalid handle is an error. */
// src: DW4 src/cri/sfdcond.c SFD_GetMvInf
int SFD_GetMvInf(void *sfd, SfdMvInf *out) {
    SfdPly *hn = sfd;
    int r = SFLIB_CheckHn(hn);
    if (r != 0) {
        return sfd_ReportError(0, 0xFF000114);
    }
    *out = hn->mvInf;
    return r;
}

/* The first word of an element's work, its library handle. An invalid handle is an error. */
// src: DW4 src/cri/sfdcond.c SFD_GetTrHn
int SFD_GetTrHn(void *sfd, int index, int *out) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000117);
    }
    SFSET_GetTrHn(hn, index, out);
    return 0;
}

/* The movie's Sofdec header, or 0 before one was read. An invalid handle is an error. */
// src: DW4 src/cri/sfdcond.c SFD_GetSofdecHeader
int SFD_GetSofdecHeader(SfdPly *hn, char **data, int *size) {
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF00011C);
    }
    if (hn->hdr.valid != 0) {
        *data = hn->hdr.data;
        *size = hn->hdr.size;
    } else {
        *data = 0;
        *size = 0;
    }
    return 0;
}
