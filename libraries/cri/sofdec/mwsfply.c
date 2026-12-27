// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfply.c */
/* CRI Sofdec player: starting and feeding its Sofdec handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfply.c. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

void mwSfdStartFnameSub(MwsfdPly *ply, char *fname, int ofst, int nsct);

char D_00220C70[32] = "E20010703F mwPlySfdStandby: ";

char D_00220C90[32] = "E20010703G mwPlySfdStart: ";

char D_00220CB0[48] = "E10821A : Invalid value of SFD_GetPaStat : %d";

char D_00220D40[48] = "E1122601: mwPlyStartFname: handle is invalid.";

char D_00220D70[48] = "E10915C: mwPlyStartFname: fname is NULL.";

/* Makes the Sofdec handle ready: it decodes ahead but shows nothing yet; -311 on an error. */
// src: DW4 src/cri/mwsfply.c mwPlySfdStandby
int mwPlySfdStandby(MwsfdPly *ply) {
    int err = SFD_Standby(ply->sfd);

    if (err != 0) {
        MWSFLIB_SetErrCode(-311);
        MWSFSVM_Error(D_00220C70 /* "E20010703F mwPlySfdStandby: " */);
        err = -311;
    }
    return err;
}

extern char D_00220C90[];

/* Starts the Sofdec handle; -307 on an error. */
// src: DW4 src/cri/mwsfply.c mwPlySfdStart
int mwPlySfdStart(MwsfdPly *ply) {
    int err = SFD_Start(ply->sfd);

    if (err != 0) {
        MWSFLIB_SetErrCode(-307);
        MWSFSVM_Error(D_00220C90 /* "E20010703G mwPlySfdStart: " */);
        err = -307;
    }
    return err;
}

/* Where data can be written into the input buffer: the first piece's address and length, and the length of the
   tail. */
// src: DW4 src/cri/mwsfply.c mwPlySfdGetWritePtr
void mwPlySfdGetWritePtr(MwsfdPly *ply, char **data, int *len, int *tailLen) {
    SfdBufStat stat;

    SFD_GetWritePtr(ply->sfd, &stat);
    *data = stat.ck0.data;
    *len = stat.ck0.len;
    *tailLen = stat.tailLen;
}

/* Tells the input buffer how much was written. */
// src: DW4 src/cri/mwsfply.c mwPlySfdAddWritePtr
void mwPlySfdAddWritePtr(MwsfdPly *ply, int len1, int len2) {
    void *sfd = ply->sfd;

    if (len1 >= 0) {
        SFD_AddWritePtr(sfd, len1, len2);
    }
}

extern char D_00220CB0[];

/* 1 while the player is paused. */
// src: DW4 src/cri/mwsfply.c mwPlyIsPause
int mwPlyIsPause(MwsfdPly *ply) {
    int stat = SFD_GetPaStat(ply->sfd);
    int result;

    if (stat == 0) {
        result = 0;
    } else if (stat == 1) {
        result = 1;
    } else {
        MWSFSVM_Error(D_00220CB0 /* "E10821A : Invalid value of SFD_GetPaStat : %d" */, stat);
        result = 0;
    }
    return result;
}

/* Tells the player that no more data will come. */
// src: DW4 src/cri/mwsfply.c mwPlyTermSupply
void mwPlyTermSupply(MwsfdPly *ply) {
    SFD_TermSupply(ply->sfd);
}

extern char D_00220D40[];
extern char D_00220D70[];

/* Plays a file from its start. */
// src: DW4 src/cri/mwsfply.c mwPlyStartFname
void mwPlyStartFname(MwsfdPly *ply, char *fname) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220D40 /* "E1122601: mwPlyStartFname: handle is invalid." */);
        return;
    }
    if (fname == 0) {
        MWSFSVM_Error(D_00220D70 /* "E10915C: mwPlyStartFname: fname is NULL." */);
        return;
    }
    mwSfdStartFnameSub(ply, fname, 0, -1);
}
