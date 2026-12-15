// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_2.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/cri_adxt.h"
#include "cri/string_2.h"
#include "sdk/libkernl.h"
#include "cri/adx_ps2.h"
#include "cri/adxrna.h"
#include "cri/adxsjd.h"
#include "cri/adxstm.h"
#include "cri/adxamp.h"
#include "cri/adxdcd.h"
#include "cri/adxcrs.h"
#include "cri/adxerrs.h"
#include "cri/cri_adxf.h"
#include "cri/sj.h"
#include "cri/lsc.h"
#include "cri/ps2rna.h"

int ADXRNA_GetOutMode__as_ADXM_Lock(void) __asm__("ADXM_Lock");

// src: DW4 src/cri/adxt.c ADXT_GetOutMode
int ADXT_GetOutMode(void) __asm__("SFLIB_LockCs");

int ADXT_GetOutMode(void)  {
    return ADXRNA_GetOutMode__as_ADXM_Lock();
}

// src: DW4 src/cri/adxt.c ADXT_GetDrctLvl
int ADXT_GetDrctLvl(AdxtObj *adxt)  {
    return 0;
}
