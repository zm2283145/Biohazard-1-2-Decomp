// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_scan.c */
/* CRI Sofdec player, creation: the stream joint it reads from, the picture user buffer and its memory blocks.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

#define MWSFD_MALLOC_MAX 32
#define MWSFD_ADDINF_BUF_SIZE 0x20000


typedef enum SfdSupplyKind {
    SFD_SUPPLY_INPUT_RING = 0,    /* the player's input ring */
    SFD_SUPPLY_MEM = 1,           /* a memory buffer */
    SFD_SUPPLY_USR = 2            /* a caller's SJ */
} SfdSupplyKind;

typedef struct SfdSupplyPrm {
    SfdSupplyKind kind;
    SfdSj *sj;
    unsigned int buf;
    int size;
    int xsize;
    int rsv;                      /* 0 here; a positive value makes SFD refuse a ring supply */
} SfdSupplyPrm;

void *MWSFD_Malloc(MwsfdPly *ply, int size);
void mwsfcre_AllFree(MwsfdPly *ply);

char E20010703B_MWSFCRE_SetSupplySj[40] = "E20010703B MWSFCRE_SetSupplySj: ";

char mwPlyAttachPicUsrBuf_short_msg[56] = "E02120503: mwPlyAttachPicUsrBuf(): bufsize is short.";

char E2053003_not_enough_work_sfx_wk[40] = "E2053003: not enough work: sfx_wk";

char E2053004_not_enough_work_ainfsj_buf[40] = "E2053004: not enough work: ainfsj_buf";

/* Tells the Sofdec handle which stream joint it reads from and where that joint's buffer is: the player's own ring,
   a movie in memory, or the caller's joint. */
// src: DW4 src/cri/mwsfcre.c MWSFCRE_SetSupplySj
void MWSFCRE_SetSupplySj(MwsfdPly *ply) {
    SfdSj *sj = ply->sj;
    void *sfd = ply->sfd;
    SfdSupplyPrm prm;

    if (sj == 0) {
        return;
    }
    if (sj == ply->memSj) {
        prm.kind = SFD_SUPPLY_MEM;
        prm.sj = sj;
        prm.buf = (unsigned int)ply->memBuf;
        prm.size = ply->memSize;
        prm.xsize = 0;
        prm.rsv = 0;
    } else if (sj == ply->defSj) {
        prm.kind = SFD_SUPPLY_INPUT_RING;
        prm.sj = sj;
        prm.buf = (unsigned int)ply->inputBuf;
        prm.size = ply->inputBufSize;
        prm.xsize = ply->inputXSize;
        prm.rsv = 0;
    } else {
        prm.kind = ply->srcType;
        prm.sj = sj;
        prm.buf = ply->srcBuf;
        prm.size = ply->srcSize;
        prm.xsize = ply->srcXSize;
        prm.rsv = 0;
    }
    if (SFD_SetSupplySj(sfd, &prm) != 0) {
        MWSFLIB_SetErrCode(-312);
        MWSFSVM_Error(E20010703B_MWSFCRE_SetSupplySj);
    }
}

void mwsfcre_AttachPicUsrBuf(MwsfdPly *ply);

/* Makes the caller's buffer the picture user buffer; with buf at 0 the player's own one is used again. */
// src: DW4 src/cri/mwsfcre.c mwPlyAttachPicUsrBuf
void mwPlyAttachPicUsrBuf(MwsfdPly *ply, char *buf, int size, int unit) {
    MwsfdPicUsrBuf *ub = &ply->attPicUsrBuf;
    MwsfdPicUsrBuf *sys = &ply->sysPicUsrBuf;

    if (buf == 0) {
        ub->addr = 0;
        ub->size = 0;
        ub->unit = 0;
        ply->picUsrBuf = sys;
    } else {
        if (size < (ply->cre.nfrmPoolWk + 4) * unit) {
            MWSFSVM_Error(mwPlyAttachPicUsrBuf_short_msg);
            return;
        }
        ub->addr = buf;
        ub->size = size;
        ub->unit = unit;
        ply->picUsrBuf = ub;
    }
    mwsfcre_AttachPicUsrBuf(ply);
}

/* Makes the ring stream joint over the player's input buffer. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_CreateSj
SfdSj *mwsfcre_CreateSj(MwsfdPly *ply) {
    return SJRBF_Create(ply->inputBuf, ply->inputBufSize, ply->inputXSize);
}

/* Makes the caller's work area the one the player takes its memory from, with no blocks taken. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_InitMemMng
void mwsfcre_InitMemMng(MwsfdPly *ply, MwsfdCreInf *cprm) {
    MwsfdMemPool *pool = &ply->pool;
    void **blk = &ply->mallocBlk[MWSFD_MALLOC_MAX - 1];
    int i;

    pool->base = cprm->work;
    pool->size = cprm->workSize;
    pool->cur = cprm->work;
    pool->used = 0;
    ply->mallocCnt = 0;
    for (i = MWSFD_MALLOC_MAX - 1; i >= 0; i--) {
        *blk-- = 0;
    }
}

/* Takes the effects' work area and, if in use, the buffer for additional information; -1 when there is no memory. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_MallocCompoWork
int mwsfcre_MallocCompoWork(MwsfdPly *ply) {
    MwsfdCreInf *cre = &ply->cre;
    int size = MWSFSFX_CalcHnWorkSiz(cre->maxWidth, cre->maxHeight);
    char *work = MWSFD_Malloc(ply, size);
    char *addInf;

    if (work == 0) {
        MWSFSVM_Error(E2053003_not_enough_work_sfx_wk);
        mwsfcre_AllFree(ply);
        return -1;
    }
    ply->sfxWork = work;
    ply->sfxWorkSize = size;
    if (MWSFTAG_IsUseAinfSj(cre) == 1) {
        addInf = MWSFD_Malloc(ply, MWSFD_ADDINF_BUF_SIZE);
        if (addInf == 0) {
            MWSFSVM_Error(E2053004_not_enough_work_ainfsj_buf);
            mwsfcre_AllFree(ply);
            return -1;
        }
        ply->addInfBase = addInf;
        ply->addInfSize = MWSFD_ADDINF_BUF_SIZE;
    } else {
        ply->addInfBase = 0;
        ply->addInfSize = 0;
    }
    return 0;
}

/* Counts a memory block in. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_IncMallocCnt
int mwsfcre_IncMallocCnt(MwsfdPly *ply) {
    return ++ply->mallocCnt;
}

/* Counts a memory block out. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_DecMallocCnt
int mwsfcre_DecMallocCnt(MwsfdPly *ply) {
    return --ply->mallocCnt;
}

/* How many memory blocks the player holds. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_GetMallocCnt
int mwsfcre_GetMallocCnt(MwsfdPly *ply) {
    return ply->mallocCnt;
}
