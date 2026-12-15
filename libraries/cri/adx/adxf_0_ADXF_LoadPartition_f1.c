// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxf_0_ADXF_LoadPartition_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/cri_adxf.h"

/* Loads a partition's file list from a file, with no directory given. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartition
int ADXF_LoadPartition(int ptid, const char *fname, AdxfPtInfo *ptinfo)  {
    return ADXF_LoadPartitionEx(ptid, fname, 0, ptinfo);
}
