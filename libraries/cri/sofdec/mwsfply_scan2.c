// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfply_scan2.c */
/* CRI Sofdec player: playing from memory or from a stream joint, the file request, and stopping the decoder.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfply.c. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

int strlen(const char *s);
char *strcpy(char *dst, const char *src);
char *strncpy(char *dst, const char *src, int n);
void mw_sfd_start_ex(MwsfdPly *ply);

char D_00220DA0[48] = "E1122610 mwSfdStartMem: handle is invalid.";

char D_00220DD0[48] = "E1122609 mwSfdStartSj: handle is invalid.";

char D_00220E00[32] = "E2003 mwSfdStop:can't stop SFD";

char D_00220EE0[32] = "E211121: filename is longer.";

/* Sets the counts of frames handed out and given back to 0. */
// src: DW4 src/cri/mwsfply.c mwsfd_InitForStart
void mwsfd_InitForStart(MwsfdPly *ply) {
    ply->limit = 0;
    ply->count = 0;
}

extern char D_00220DA0[];

/* Plays a movie that lies in memory. */
// src: DW4 src/cri/mwsfply.c mwSfdStartMem
void mwSfdStartMem(MwsfdPly *ply, char *buf, int size) {
    SfdSj *sj;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220DA0 /* "E1122610 mwSfdStartMem: handle is invalid." */);
        return;
    }
    mwSfdStopDec(ply);
    ply->memSj->vtbl->destroy(ply->memSj);
    sj = SJMEM_Create(buf, size);
    ply->memSj = sj;
    ply->sj = sj;
    ply->memBuf = buf;
    ply->memSize = size;
    mw_sfd_start_ex(ply);
    MWSFCRE_SetSupplySj(ply);
}

extern char D_00220DD0[];

/* Plays a movie from the caller's stream joint. */
// src: DW4 src/cri/mwsfply.c mwSfdStartSj
void mwSfdStartSj(MwsfdPly *ply, SfdSj *sj) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220DD0 /* "E1122609 mwSfdStartSj: handle is invalid." */);
        return;
    }
    mwSfdStopDec(ply);
    ply->sj = sj;
    ply->srcType = 2;
    ply->srcBuf = 0;
    ply->srcSize = 0;
    ply->srcXSize = 0;
    mw_sfd_start_ex(ply);
    MWSFCRE_SetSupplySj(ply);
}

extern char D_00220EE0[];

/* Copies the file name into the player, cut off when it is too long. */
// src: DW4 src/cri/mwsfply.c MWSFPLY_RecordFname
void MWSFPLY_RecordFname(MwsfdPly *ply, const char *fname) {
    if (ply->fnameMax < strlen(fname)) {
        MWSFSVM_Error(D_00220EE0 /* "E211121: filename is longer." */);
        strncpy(ply->fname, fname, ply->fnameMax);
        return;
    }
    strcpy(ply->fname, fname);
}

/* Asks the player's server to start reading a whole file. */
void MWSFPLY_ReqStartFname(MwsfdPly *ply, const char *fname) {
    MWSFPLY_RecordFname(ply, fname);
    ply->stmReq = 1;
    ply->stmDir = 0;
    ply->stmOfst = 0;
    ply->stmNsct = 0xFFFFF;
}

extern char D_00220E00[]; /* "E2003 mwSfdStop:can't stop SFD" */
int SFD_Stop(void *sfd);

/* Stops the player's Sofdec handle, its sound stream feeder and any file read. */
void mwSfdStopDec(MwsfdPly *ply) {
    void *sfd = ply->sfd;

    if (sfd != 0) {
        mwlSfdSleepDecSvr(ply);
        ply->stat = 0;
        if (SFD_Stop(sfd) != 0) {
            MWSFLIB_SetErrCode(-308);
            MWSFSVM_Error(D_00220E00);
        }
        mwsst_Stop(&ply->sst);
        ply->rsv = 0;
        if (ply->stm != 0) {
            MWSTM_ReqStop(ply->stm);
        }
    }
}
