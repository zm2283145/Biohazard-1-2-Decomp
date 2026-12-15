// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B60D8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B60D8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002B5570 sceMc2CreateFileAsync
#include "other/status_report_wrapper.h"

/* Runs sceMc2CreateFileAsync and waits for its result. */
// src: SYPHON src/lib/func_002B60D8.c sceMc2CreateFile
DEFINE_STATUS_REPORT_WRAPPER(sceMc2CreateFile, func_002B5570)
