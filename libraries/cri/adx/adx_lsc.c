// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adx_lsc.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_lsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/structs_2.h"
#include "cri/adx_crs.h"
#include "cri/adx_errs.h"
#include "cri/adx_fs.h"
#include "cri/lsc_2.h"
#include "cri/cri_adxt_2.h"

Sint32 LSC_GetNumStm(void*);

void LSC_SetLpFlg(void*, Sint32);

void LSC_ResetEntry(void*);

char D_0021BF70[48] = "E02080848 ADXT_EntryFname: parameter error";

char D_0021BFA0[32] = "E0010601:Can't entry file ";

char D_0021BFC0[48] = "E02080855 ADXT_EntryAfs: parameter error";

char D_0021BFF0[40] = "E0071301 ADXT_EntryAfs: can't entry ";

char D_0021C048[48] = "E02080851 ADXT_SetSeamlessLp: parameter error";

char D_0021C078[48] = "E02080852 ADXT_StartFnameLp: parameter error";

char D_0021C0A8[48] = "E02080854 ADXT_GetNumFiles: parameter error";

char D_0021C0D8[48] = "E02080849 ADXT_ResetEntry: parameter error";

// src: SF3 src/anniversary/cri/libadxe/adx_lsc.c ADXT_EntryFname
void ADXT_EntryFname(ADXT adxt, Char8* fname)  {
    void* lsc = adxt->lsc;

    if (adxt == NULL) {
        ADXERR_CallErrFunc1(D_0021BF70 /* "E02080848 ADXT_EntryFname: parameter error" */);
        return;
    }

    if (LSC_EntryFname(lsc) < 0) {
        ADXERR_CallErrFunc2(D_0021BFA0 /* "E0010601:Can't entry file " */, fname);
    }
}

extern char D_0021BFC0[];

extern char D_0021BFF0[];

// src: SF3 src/anniversary/cri/libadxe/adx_lsc.c ADXT_EntryAfs
void ADXT_EntryAfs(ADXT adxt, Sint32 patid, Sint32 fid)  {
    Char8 error[16];
    void* dir;
    Sint32 ofst;
    Sint32 fnsct;

    void* lsc = adxt->lsc;

    if (adxt == NULL) {
        ADXERR_CallErrFunc1(D_0021BFC0 /* "E02080855 ADXT_EntryAfs: parameter error" */);
        return;
    }

    if (ADXF_GetFnameRangeEx(patid, fid, adxt->unkB0, &dir, &ofst, &fnsct) == 0) {
        LSC_EntryFileRange(lsc, ADXF_GetFnameFromPt(patid), dir, ofst, fnsct);
        return;
    }

    ADXERR_ItoA2(patid, fid, error, 16);
    ADXERR_CallErrFunc2(D_0021BFF0 /* "E0071301 ADXT_EntryAfs: can't entry " */, error);
}

void ADXT_StartSeamless(ADXT adxt);

extern char D_0021C048[];

// src: SF3 src/anniversary/cri/libadxe/adx_lsc.c ADXT_SetSeamlessLp
void ADXT_SetSeamlessLp(ADXT adxt, Sint32 flg)  {
    if (adxt == NULL) {
        ADXERR_CallErrFunc1(D_0021C048 /* "E02080851 ADXT_SetSeamlessLp: parameter error" */);
        return;
    }

    LSC_SetLpFlg(adxt->lsc, flg);
}

extern char D_0021C078[];

// src: SF3 src/anniversary/cri/libadxe/adx_lsc.c ADXT_StartFnameLp
void ADXT_StartFnameLp(ADX_TALK* adxt, Char8* fname)  {
    void* lsc;

    if (adxt == NULL || fname == NULL) {
        ADXERR_CallErrFunc1(D_0021C078 /* "E02080852 ADXT_StartFnameLp: parameter error" */);
        return;
    }

    lsc = adxt->lsc;
    LSC_Stop(lsc);
    ADXT_EntryFname(adxt, fname);
    LSC_SetLpFlg(lsc, 1);
    ADXT_StartSeamless(adxt);
}

// src: SF3 src/anniversary/cri/libadxe/adx_lsc.c ADXT_ReleaseSeamless
void ADXT_ReleaseSeamless(ADXT adxt)  {
    // Do nothing
}

extern char D_0021C0A8[];

// src: SF3 src/anniversary/cri/libadxe/adx_lsc.c ADXT_GetNumFiles
Sint32 ADXT_GetNumFiles(ADXT adxt)  {
    if (adxt == NULL) {
        ADXERR_CallErrFunc1(D_0021C0A8 /* "E02080854 ADXT_GetNumFiles: parameter error" */);
        return -1;
    }

    return LSC_GetNumStm(adxt->lsc);
}

extern char D_0021C0D8[];

// src: SF3 src/anniversary/cri/libadxe/adx_lsc.c ADXT_ResetEntry
void ADXT_ResetEntry(ADXT adxt)  {
    if (adxt == NULL) {
        ADXERR_CallErrFunc1(D_0021C0D8 /* "E02080849 ADXT_ResetEntry: parameter error" */);
        return;
    }

    if (adxt->stat != ADXT_STAT_STOP) {
        return;
    }

    LSC_ResetEntry(adxt->lsc);
}
