// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B5F98_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B5F98.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "other/status_report_wrapper.h"

/* Runs sceMc2GetInfoAsync and waits for its result. */
// src: SYPHON src/lib/func_002B5F98.c sceMc2GetInfo
DEFINE_STATUS_REPORT_WRAPPER(sceMc2GetInfo, sceMc2GetInfoAsync)
