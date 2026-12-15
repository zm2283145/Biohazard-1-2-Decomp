// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* FILE 2 ONLY | libraries > cri > adx > adx_stmc_f2.c */
/* CRI ADX file streams: counting errors of the stream joint.
   From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_stmc.c. */
#include "cri/adx_errs.h"

extern Sint32 adxstm_sj_internal_error_cnt;

/* Counts an error in the stream joint. */
// src: SF3 src/anniversary/cri/libadxe/adx_stmc.c adxstm_sj_internal_error
void adxstm_sj_internal_error(void) {
    adxstm_sj_internal_error_cnt += 1;
}
