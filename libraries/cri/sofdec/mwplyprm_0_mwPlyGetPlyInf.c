// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlyGetPlyInf.c */
/* CRI Sofdec player: its counts of frames not shown.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

typedef struct MwsfdPlyInf {
    int drop_frm_cnt;
    int skip_dec_cnt;
    int skip_disp_cnt;
    int skip_emptyb_cnt;
    int no_supply_cnt;
} MwsfdPlyInf;

int mwPlyGetNumSkipDec(MwsfdPly *ply);
int mwPlyGetNumSkipEmptyB(MwsfdPly *ply);
int mwPlyGetNumDropFrm(MwsfdPly *ply);

char D_00221498[48] = "E202191: mwPlyGetPlyInf: handle is invalid.";

/* Gives the counts of frames dropped, not decoded, not shown, skipped as empty and not supplied in time. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetPlyInf
void mwPlyGetPlyInf(MwsfdPly *ply, MwsfdPlyInf *out) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221498 /* "E202191: mwPlyGetPlyInf: handle is invalid." */);
        return;
    }
    SFD_GetPlyInf(mwPlyGetSfdHn(ply), &inf);
    out->drop_frm_cnt = mwPlyGetNumDropFrm(ply);
    out->skip_dec_cnt = mwPlyGetNumSkipDec(ply);
    out->skip_disp_cnt = mwPlyGetNumSkipDisp(ply);
    out->skip_emptyb_cnt = mwPlyGetNumSkipEmptyB(ply);
    out->no_supply_cnt = inf.noSupply;
}
