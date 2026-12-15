// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* FILE 2 ONLY | libraries > cri > adx > adx_sjd_3_f2.c */
/* CRI ADX stream decoder: its input, and what the data is like.
   From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_sjd.c. */
#define ADXB_GetBlkSmpl func_00124BA8
#define ADXB_GetSfreq func_00124B30
#define ADXB_SetAc3InSj func_00122B00
#define ADXB_SetAhxInSj notify_optional_AHX_plugin_of_outer_input_stream_replacement
#include "cri/adx_bahx.h"
#include "cri/adx_bsc.h"

/* Sets the stream joint the data comes from, also for the AHX and AC-3 parts. */
// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c ADXSJD_SetInSj
void ADXSJD_SetInSj(ADXSJD sjd, SJ sj) {
    sjd->sji = sj;
    ADXB_SetAhxInSj(sjd->adxb, sj);
    ADXB_SetAc3InSj(sjd->adxb, sj);
}

/* The sample rate of the data. */
// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c ADXSJD_GetSfreq
Sint32 ADXSJD_GetSfreq(ADXSJD sjd) {
    return ADXB_GetSfreq(sjd->adxb);
}

/* How many samples of one channel a block holds. */
// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c ADXSJD_GetBlkSmpl
Sint32 ADXSJD_GetBlkSmpl(ADXSJD sjd) {
    return ADXB_GetBlkSmpl(sjd->adxb);
}
