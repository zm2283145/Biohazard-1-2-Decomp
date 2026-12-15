// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_inis_0_adxt_exec_main_nothrd.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_inis.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/structs_2.h" // This import shouldn't be necessary, but right now it is
#include "cri/adx_crs.h"
#include "cri/adx_errs.h"
#include "cri/adx_rnap.h"
#include "cri/adx_sjd.h"
#include "cri/adx_stmc.h"
#include "cri/adx_tlk.h"
#include "cri/dtx_2.h"
#include "cri/lsc_2.h"
#include "cri/lsc_err.h"
#include "cri/lsc_ini.h"
#include "cri/svm_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/cri_mw.h"
#include "cri/string_5.h"

Sint32 adxt_exec_tsvr(void* object);

Sint32 adxt_exec_fssvr(void* object);

Sint32 adxt_exec_main_thrd(void* object);

// src: SF3 src/anniversary/cri/libadxe/adx_inis.c adxt_exec_main_nothrd
Sint32 adxt_exec_main_nothrd(void* object)  {
    adxt_exec_tsvr(NULL);
    adxt_exec_fssvr(NULL);
    adxt_exec_main_thrd(NULL);
    return 0;
}

Sint32 adxt_exec_tsvr(void* object);

Sint32 adxt_exec_fssvr(void* object);
