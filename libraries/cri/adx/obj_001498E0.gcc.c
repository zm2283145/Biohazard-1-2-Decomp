// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > obj_001498E0.gcc.c */
/* CRI ADX stream decoder (ADXSJD): its state, its stream joints and its sample limit.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001498E0.gcc.c. */
#define func_0013F870 ADXB_SetAc3InSj
#define func_0013F8A0 ADXB_SetAc3DecSmpl
#define func_0013FA58 ADXB_SetAhxInSj
#define func_0013FA88 ADXB_SetAhxDecSmpl
#define func_00149940 ADXSJD_GetStat
#define func_00149948 ADXSJD_SetInSj
#define func_00149988 ADXSJD_SetOutSj
#define func_00149998 ADXSJD_SetMaxDecSmpl
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

/* The decoder's state (ADXSJD_STAT_*). */
// src: DMC3 src/lib/cri/adx/obj_001498E0.gcc.c func_00149940
char func_00149940(AdxSjdObj *sjd) {
    return sjd->stat;
}

/* Sets the stream joint the decoder reads from, also in its AHX and AC-3 parts. */
// src: DMC3 src/lib/cri/adx/obj_001498E0.gcc.c func_00149948
void func_00149948(AdxSjdObj *sjd, SfdSj *sji) {
    sjd->sji = sji;
    func_0013FA58(sjd->adxb, sji);
    func_0013F870(sjd->adxb, sji);
}

/* Sets the stream joint that gets the samples of channel ch. */
// src: DMC3 src/lib/cri/adx/obj_001498E0.gcc.c func_00149988
void func_00149988(AdxSjdObj *sjd, int ch, SfdSj *sjo) {
    sjd->sjo[ch] = sjo;
}

/* Limits how many samples one step decodes, also in the AHX and AC-3 parts. */
// src: DMC3 src/lib/cri/adx/obj_001498E0.gcc.c func_00149998
void func_00149998(AdxSjdObj *sjd, int nsmpl) {
    sjd->maxdecsmpl = nsmpl;
    func_0013FA88(sjd->adxb, nsmpl);
    func_0013F8A0(sjd->adxb, nsmpl);
}
