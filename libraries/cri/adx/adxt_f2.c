// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > cri > adx > adxt_f2.c */
/* CRI ADX player: what it plays, its volume and its loops.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#define ADXSJD_GetFmtBps func_0012D6D8
#define ADXT_GetFmtBps func_001322A8
#define ADXT_GetHdrLen func_00132258
#define E02080818_ADXT_GetDecNumSmpl_parameter_error D_00223D98
#define E02080821_ADXT_GetFmtBps_parameter_error D_002238D8
#define E02080822_ADXT_GetHdrLen_parameter_error D_002238A8
#define E02080824_ADXT_GetOutVol_parameter_error D_00223A28
#define E02080828_ADXT_SetLpFlg_parameter_error D_00223C70
#define E02080829_ADXT_GetLpCnt_parameter_error D_00223C40
#define E02080860_ADXT_SetKeyString_parameter_error D_00223DC8
#define E02080871_ADXT_GetOutBalance_parameter_error D_002239C8
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

extern char E02080822_ADXT_GetHdrLen_parameter_error[];
extern char E02080821_ADXT_GetFmtBps_parameter_error[];
extern char E02080871_ADXT_GetOutBalance_parameter_error[];
extern char E02080824_ADXT_GetOutVol_parameter_error[];
extern char E02080829_ADXT_GetLpCnt_parameter_error[];
extern char E02080828_ADXT_SetLpFlg_parameter_error[];
extern char E02080818_ADXT_GetDecNumSmpl_parameter_error[];
extern char E02080860_ADXT_SetKeyString_parameter_error[];

char D_002238A8[48] = "E02080822 ADXT_GetHdrLen: parameter error";

char D_002238D8[48] = "E02080821 ADXT_GetFmtBps: parameter error";

char D_002239C8[48] = "E02080871 ADXT_GetOutBalance: parameter error";

char D_00223A28[48] = "E02080824 ADXT_GetOutVol: parameter error";

char D_00223C40[48] = "E02080829 ADXT_GetLpCnt: parameter error";

char D_00223C70[48] = "E02080828 ADXT_SetLpFlg: parameter error";

char D_00223D98[48] = "E02080818 ADXT_GetDecNumSmpl: parameter error";

char D_00223DC8[48] = "E02080860 ADXT_SetKeyString: parameter error";

/* The length of the ADX header; 0 before it has been read. -1, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetHdrLen
int ADXT_GetHdrLen(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080822_ADXT_GetHdrLen_parameter_error);
        return -1;
    }
    if (adxt->stat >= ADXT_STAT_PREP) {
        return ADXSJD_GetHdrLen(adxt->sjd);
    }
    return 0;
}

/* The bits per sample of the data; 0 before its header has been read. -1, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetFmtBps
int ADXT_GetFmtBps(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080821_ADXT_GetFmtBps_parameter_error);
        return -1;
    }
    if (adxt->stat >= ADXT_STAT_PREP) {
        return ADXSJD_GetFmtBps(adxt->sjd);
    }
    return 0;
}

/* The left to right balance; 0, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetOutBalance
int ADXT_GetOutBalance(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080871_ADXT_GetOutBalance_parameter_error);
        return 0;
    }
    return adxt->outbalance;
}

/* The volume; 0, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetOutVol
int ADXT_GetOutVol(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080824_ADXT_GetOutVol_parameter_error);
        return 0;
    }
    return adxt->outvol;
}

/* How many times the sound has looped. -1, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetLpCnt
int ADXT_GetLpCnt(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080829_ADXT_GetLpCnt_parameter_error);
        return -1;
    }
    return adxt->lpcnt;
}

/* Sets whether the player follows the loop in the data. */
// src: DW4 src/cri/adxt.c ADXT_SetLpFlg
void ADXT_SetLpFlg(AdxtObj *adxt, int flg) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080828_ADXT_SetLpFlg_parameter_error);
        return;
    }
    adxt->lpflg = flg;
}

/* How many samples have been decoded. -1, after an error report, without a handle. */
// src: DW4 src/cri/adxt.c ADXT_GetDecNumSmpl
int ADXT_GetDecNumSmpl(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080818_ADXT_GetDecNumSmpl_parameter_error);
        return -1;
    }
    return ADXSJD_GetDecNumSmpl(adxt->sjd);
}

/* Sets the key text of the handle's stream. */
// src: DW4 src/cri/adxt.c ADXT_SetKeyString
void ADXT_SetKeyString(AdxtObj *adxt, char *str) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080860_ADXT_SetKeyString_parameter_error);
        return;
    }
    ADXSJD_SetExtString(adxt->sjd, str);
}
