// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014A8A0.gcc.c */
/* CRI ADX stream decoder (ADXSJD): the trap length, the format and the sampling rate.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014A8A0.gcc.c. */
#define func_00141980 ADXB_GetFormat
#define func_001419B8 ADXB_GetSfreq
#define func_0014A958 ADXSJD_SetTrapDtLen
#define func_0014A960 ADXSJD_GetTrapDtLen
#define func_0014A998 ADXSJD_GetFormat
#define func_0014A9B0 ADXSJD_GetSfreq
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

/* Sets the byte count kept for the trap function. */
// src: DMC3 src/lib/sdk/obj_0014A8A0.gcc.c func_0014A958
void func_0014A958(AdxSjdObj *sjd, int len) {
    sjd->dtrpdtlen = len;
}

/* The byte count kept for the trap function. */
// src: DMC3 src/lib/sdk/obj_0014A8A0.gcc.c func_0014A960
int func_0014A960(AdxSjdObj *sjd) {
    return sjd->dtrpdtlen;
}

/* The sound's format (ADXB_FORMAT_*). */
// src: DMC3 src/lib/sdk/obj_0014A8A0.gcc.c func_0014A998
int func_0014A998(AdxSjdObj *sjd) {
    return func_00141980(sjd->adxb);
}

/* The sound's sampling rate. */
// src: DMC3 src/lib/sdk/obj_0014A8A0.gcc.c func_0014A9B0
int func_0014A9B0(AdxSjdObj *sjd) {
    return func_001419B8(sjd->adxb);
}
