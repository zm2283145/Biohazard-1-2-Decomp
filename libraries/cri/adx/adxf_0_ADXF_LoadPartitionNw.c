// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_LoadPartitionNw.c */
/* CRI ADXF: loading an archive list.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#define ADXF_LoadPartitionNw begin_filename_AFS_load_using_shared_aligned_scratch_mode_zero
#define adxf_ldptnw_work D_001EF7C0
#include "cri/cri_adxf.h"

#define ADXF_LDPTNW_TMPBUF ((void *)((int)&adxf_ldptnw_work[144] & ~0x3F))

extern char adxf_ldptnw_work[8528];

/* Loads an archive's file list. Starts the load and does not wait; the shared scratch buffer holds the list while it
   loads. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionNw
int ADXF_LoadPartitionNw(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtNwEx(ptid, fname, dir, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}
