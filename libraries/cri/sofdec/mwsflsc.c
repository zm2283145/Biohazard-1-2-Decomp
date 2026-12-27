// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc.c */
/* CRI Sofdec player: playing a list of files without a gap (seamless playing).
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/lsc.h"
#include "cri/cri_adxf.h"

char D_00221D88[48] = "E1122633: mwPlyEntryFname: handle is invalid.";

char D_00221DB8[48] = "E10915B: mwPlyEntryFname: fname is NULL.";

char D_00221DE8[48] = "E204021: mwPlyEntryFname: Can't entry file'%s'";

char D_00221E18[56] = "E1122634: mwPlyStartSeamless: handle is invalid.";

char D_00221F48[48] = "E1122636: mwPlyEntryAfs: handle is invalid.";

char D_00221F78[56] = "E008311 mwPlyEntryAfs: can't entry pid=%d fid=%d";

/* Puts a file at the end of the player's list; on an error the player goes to its error state. */
// src: DW4 src/cri/mwsflsc.c mwPlyEntryFname
void mwPlyEntryFname(MwsfdPly *ply, const char *fname) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221D88 /* "E1122633: mwPlyEntryFname: handle is invalid." */);
        return;
    }
    if (fname == 0) {
        MWSFSVM_Error(D_00221DB8 /* "E10915B: mwPlyEntryFname: fname is NULL." */);
        return;
    }
    if (LSC_EntryFname(ply->lsc, fname) < 0) {
        ply->stat = MWSFD_STAT_ERROR;
        MWSFSVM_Error(D_00221DE8 /* "E204021: mwPlyEntryFname: Can't entry file'%s'" */, fname);
        return;
    }
    ply->nEntry++;
}

extern char D_00221E18[];

/* Starts playing the list: linked streams on, reading from the player's own input buffer. */
// src: DW4 src/cri/mwsflsc.c mwPlyStartSeamless
void mwPlyStartSeamless(MwsfdPly *ply) {
    SfdSj *sj;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221E18 /* "E1122634: mwPlyStartSeamless: handle is invalid." */);
        return;
    }
    mwPlyLinkStm(ply, 1);
    mwSfdStartSj(ply, ply->defSj);
    MWSFPLY_SetFlowLimit(ply);
    LSC_Start(ply->lsc);
    sj = ply->sj;
    if (sj != 0) {
        sj->vtbl->reset(sj);
    }
    MWSFCRE_SetSupplySj(ply);
}

extern char D_00221F48[];
extern char D_00221F78[];

/* Puts file number fid of an AFS archive at the end of the player's list. */
// src: DW4 src/cri/mwsflsc.c mwPlyEntryAfs
void mwPlyEntryAfs(MwsfdPly *ply, int patid, int fid) {
    void *dir;
    int ofst, nsct;
    LscObj *lsc;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221F48 /* "E1122636: mwPlyEntryAfs: handle is invalid." */);
        return;
    }
    lsc = ply->lsc;
    if (ADXF_GetFnameRangeEx(patid, fid, ply->fname, &dir, &ofst, &nsct) == 0) {
        LSC_EntryFileRange(lsc, ADXF_GetFnameFromPt(patid), dir, ofst, nsct);
    } else {
        MWSFSVM_Error(D_00221F78 /* "E008311 mwPlyEntryAfs: can't entry pid=%d fid=%d" */, patid, fid);
    }
}

