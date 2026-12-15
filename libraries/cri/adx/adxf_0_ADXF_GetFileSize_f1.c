// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxf_0_ADXF_GetFileSize_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/cri_adxf.h"
#include "cri/cri_cvfs.h"

/* Returns a file's size, as the file system layer gives it. */
// src: DW4 src/cri/adxf.c ADXF_GetFileSize
int ADXF_GetFileSize(const char *fname)  {
    return cvFsGetFileSize(fname);
}
