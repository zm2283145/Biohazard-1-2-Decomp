// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_scan2.c */
/* CRI ADX player: the pan and the balance.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#define ADXRNA_GetOutBalance func_0012C5D0
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/adxrna.h"

char E02080825_ADXT_SetOutPan_parameter_error[48] = "E02080825 ADXT_SetOutPan: parameter error";

char E8101208_ADXT_SetOutPan_parameter_error[48] = "E8101208 ADXT_SetOutPan: parameter error";

char E02080870_ADXT_SetOutBalance_parameter_error[48] = "E02080870 ADXT_SetOutBalance: parameter error";

/* Sets the pan of channel ch. The player keeps it with the header's default added; the output gets pan alone. */
// src: DW4 src/cri/adxt.c ADXT_SetOutPan
void ADXT_SetOutPan(AdxtObj *adxt, int ch, int pan) {
    int defpan;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080825_ADXT_SetOutPan_parameter_error);
        return;
    }
    defpan = ADXSJD_GetDefPan(adxt->sjd, ch);
    if (defpan == -128) {
        defpan = 0;
    }
    adxt->outpan[ch] = defpan + pan; /* @bug: written before ch is checked */
    if (ch < adxt->maxnch) {
        ADXRNA_SetOutPan(adxt->rna, ch, pan);
    } else {
        ADXERR_CallErrFunc1(E8101208_ADXT_SetOutPan_parameter_error);
    }
}

/* Passes the balance on to the output and keeps what that gives back, which is always 0: the PS2 version has no
   balance. */
// src: DW4 src/cri/adxt.c ADXT_SetOutBalance
void ADXT_SetOutBalance(AdxtObj *adxt, int balance) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080870_ADXT_SetOutBalance_parameter_error);
        return;
    }
    ADXRNA_SetOutBalance(adxt->rna, balance);
    adxt->outbalance = ADXRNA_GetOutBalance(adxt->rna);
}
