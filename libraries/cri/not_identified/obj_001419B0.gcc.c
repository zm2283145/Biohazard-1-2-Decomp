// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001419B0.gcc.c */
/* CRI ADX decoder (ADXB): what the sound's header said.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001419B0.gcc.c. */
#define func_00141A20 ADXB_GetBlkLen
#define func_00141A28 ADXB_GetTotalNumSmpl
#define func_00141A30 ADXB_GetCof
#define func_00141A38 ADXB_GetLpInsNsmpl
#define func_00141A40 ADXB_GetNumLoop
#define func_00141A48 ADXB_GetLpStartPos
#define func_00141A50 ADXB_GetLpStartOfst
#define func_00141A68 ADXB_GetLpEndPos
#define func_00141A70 ADXB_GetLpEndOfst
#include "cri/adxb_ob.h" /* Outbreak's layout */

/* The length of a block in bytes. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A20
int func_00141A20(AdxbObj *adxb) {
    return adxb->blklen;
}

/* The number of samples in the sound. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A28
int func_00141A28(AdxbObj *adxb) {
    return adxb->total_nsmpl;
}

/* The cutoff frequency behind the prediction coefficients. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A30
int func_00141A30(AdxbObj *adxb) {
    return adxb->cof;
}

/* The samples inserted before the loop. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A38
int func_00141A38(AdxbObj *adxb) {
    return adxb->lp_ins_nsmpl;
}

/* The number of loops. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A40
int func_00141A40(AdxbObj *adxb) {
    return adxb->nloop;
}

/* The start of the loop in samples. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A48
int func_00141A48(AdxbObj *adxb) {
    return adxb->lp_spos;
}

/* The start of the loop in bytes; 0 without a handle. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A50
int func_00141A50(AdxbObj *adxb) {
    if (adxb != 0) {
        return adxb->lp_sofst;
    }
    return 0;
}

/* The end of the loop in samples. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A68
int func_00141A68(AdxbObj *adxb) {
    return adxb->lp_epos;
}

/* The end of the loop in bytes. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A70
int func_00141A70(AdxbObj *adxb) {
    return adxb->lp_eofst;
}
