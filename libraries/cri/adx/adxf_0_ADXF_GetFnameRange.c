// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_GetFnameRange.c */
/* CRI ADXF: the place of a file in an archive.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#include "cri/cri_adxf.h"

/* Where file flid of archive ptid lies: the archive's name, the first sector and the number of sectors. Negative,
   after an error report, for a bad number. */
// src: DW4 src/cri/adxf.c ADXF_GetFnameRange
int ADXF_GetFnameRange(int ptid, int flid, char *fname, int *ofst, int *nsct) {
    void *dir[4];

    return ADXF_GetFnameRangeEx(ptid, flid, fname, dir, ofst, nsct);
}
