// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B6058_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6058.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define func_002B53B0 sceMc2ReadFileAsync
#define sceMc2Sync2 func_00181D30
#include "other/status_report_wrapper.h"

/* Runs sceMc2ReadFileAsync and waits for its result. */
// src: SYPHON src/lib/func_002B6058.c sceMc2ReadFile
DEFINE_STATUS_REPORT_WRAPPER(sceMc2ReadFile, func_002B53B0)
