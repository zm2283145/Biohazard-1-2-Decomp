// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B6018_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6018.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define func_002B5160 sceMc2UnformatAsync
#define sceMc2Sync2 func_00181D30
#define sceMc2Unformat func_00181EA8
#include "other/status_report_wrapper.h"

/* Runs sceMc2UnformatAsync and waits for its result. */
// src: SYPHON src/lib/func_002B6018.c sceMc2Unformat
DEFINE_STATUS_REPORT_WRAPPER(sceMc2Unformat, func_002B5160)
