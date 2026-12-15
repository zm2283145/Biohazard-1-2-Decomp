// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014E1D0.gcc.c */
/* CRI ADX file stream (ADXSTM): the read flag.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014E1D0.gcc.c. */
#define func_0014E318 ADXSTM_GetReadFlg
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* 1 while a read of the stream is under way. */
// src: DMC3 src/lib/sdk/obj_0014E1D0.gcc.c func_0014E318
int func_0014E318(AdxStmObj *stm) {
    return stm->rdflg;
}
