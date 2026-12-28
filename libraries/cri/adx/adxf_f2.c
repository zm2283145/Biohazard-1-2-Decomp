// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > cri > adx > adxf_f2.c */
/* CRI ADXF: loading AFS archive lists and reading files by sector.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#define ADXF_GetFileSize func_00129CC8
#define ADXF_LoadPartitionFmgLongNw func_001283D0
#define ADXF_LoadPartitionFromAfsNw func_001283A8
#define ADXF_LoadPartitionNw begin_filename_AFS_load_using_shared_aligned_scratch_mode_zero
#define ADXF_ReadSj func_001292B8
#define ADXF_SetOcbiSw func_00129C48
#define adxf_dcache_sw adxf_ocbi_fg
#define adxf_ldptnw_work D_001F3840
#include "cri/cri_adxf.h"
#include "cri/adxstm.h"
#include "cri/adxerrs.h"
#define ADXF_LDPTNW_TMPBUF ((void *)((int)&adxf_ldptnw_work[144] & ~0x3F))

struct AdxfHandle {
    signed char used;
    signed char stat;
    signed char sjflag;
    signed char stopnw;
    AdxStmObj *stm;
    SfdSj *sj;
    int fsize_sct;
    int fsize_byte;
    int ofst;
    int rqsct_ofst;
    int rqsct;
    int rdsct;
    void *buf;
    int bsize;
    int rqrdsct;
    int skpsct;
    void *dir;
    const char *fname;
    int stm_ofst;
    int stm_nsct;
};

struct AdxfPtInfo {
    AdxfPtInfo *next;
    int size;
    int nfile;
    unsigned short nentry;
    signed char type;

    signed char rev;
    char fname[256];
    void *curdir;
    int base;
    unsigned int top;
};

extern int adxf_dcache_sw;
extern char adxf_ldptnw_work[8528];

int ADXF_LoadPartitionFromAfsFmgLongNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo)
    __asm__("ADXF_LoadPtFromAfsNw");

char D_002229D8[40] = "E9040827:'adxf' is NULL.(ADXF_Tell)";

char D_00222A60[48] = "E9040831:'adxf' is NULL.(ADXF_GetNumReadSct)";

char D_001F3840[8528] = "";

char D_00222A90[40] = "E9040832:'adxf' is NULL.(ADXF_GetStat)";

/* Loads an archive's file list into ptinfo under the number ptid. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartition
int ADXF_LoadPartition(int ptid, const char *fname, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPartitionEx(ptid, fname, 0, ptinfo);
}

/* Loads an archive's file list. Starts the load and does not wait; the shared scratch buffer holds the list while it
   loads. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionNw
int ADXF_LoadPartitionNw(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtNwEx(ptid, fname, dir, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}

/* Loads the file list of an archive that is file flid of archive afsid. Starts the load and does not wait; the
   shared scratch buffer holds the list while it loads. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionFromAfsNw
int ADXF_LoadPartitionFromAfsNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtFromAfsNwEx(ptid, afsid, flid, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}

/* As ADXF_LoadPartitionNw, for the FMG long form of the list. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionFmgLongNw
int ADXF_LoadPartitionFmgLongNw(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtFmgLongNwEx(ptid, fname, dir, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}

/* As ADXF_LoadPartitionFromAfsNw, for the FMG long form of the list. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionFromAfsFmgLongNw
int ADXF_LoadPartitionFromAfsFmgLongNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtFromAfsFmgLongNwEx(ptid, afsid, flid, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}

/* Reads nsct sectors of an open file into a stream joint. */
// src: DW4 src/cri/adxf.c ADXF_ReadSj
int ADXF_ReadSj(AdxfHandle *adxf, int nsct, SfdSj *sj) {
    return ADXF_ReadSj32(adxf, nsct, sj);
}

/* The file's read position in sectors; -3, after an error report, without a handle. */
// src: DW4 src/cri/adxf.c ADXF_Tell
int ADXF_Tell(AdxfHandle *adxf) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_002229D8 /* "E9040827:'adxf' is NULL.(ADXF_Tell)" */);
        return -3;
    }
    return adxf->ofst;
}

/* How many sectors the read has brought in; -3, after an error report, without a handle. */
// src: DW4 src/cri/adxf.c ADXF_GetNumReadSct
int ADXF_GetNumReadSct(AdxfHandle *adxf) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_00222A60 /* "E9040831:'adxf' is NULL.(ADXF_GetNumReadSct)" */);
        return -3;
    }
    return adxf->rdsct;
}

/* The file's state; -3, after an error report, without a handle. */
// src: DW4 src/cri/adxf.c ADXF_GetStat
int ADXF_GetStat(AdxfHandle *adxf) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_00222A90 /* "E9040832:'adxf' is NULL.(ADXF_GetStat)" */);
        return -3;
    }
    return adxf->stat;
}

/* Sets the switch for throwing away the cache's copy of a read buffer. */
// src: DW4 src/cri/adxf.c ADXF_SetOcbiSw
void ADXF_SetOcbiSw(int sw) {
    adxf_dcache_sw = sw;
}

/* The size of a file, asked of the CRI file system by name. */
// src: DW4 src/cri/adxf.c ADXF_GetFileSize
int ADXF_GetFileSize(const char *fname) {
    return cvFsGetFileSize(fname);
}
