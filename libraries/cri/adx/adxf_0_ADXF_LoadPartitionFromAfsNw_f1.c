// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxf_0_ADXF_LoadPartitionFromAfsNw_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define adxf_ldptnw_work D_001EF7C0
#include "cri/cri_adxf.h"

extern char adxf_ldptnw_work[8528];

#define ADXF_LDPTNW_TMPBUF ((void *)((int)&adxf_ldptnw_work[144] & ~0x3F))

/* Starts loading a partition's file list from a file inside another partition, and does not wait for it. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionFromAfsNw
int ADXF_LoadPartitionFromAfsNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo)  {
    return ADXF_LoadPtFromAfsNwEx(ptid, afsid, flid, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}
