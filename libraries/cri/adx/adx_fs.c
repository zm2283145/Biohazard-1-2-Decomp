// cc: ee-gcc2.96 -O2 -G0 -g2 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adx_fs.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_fs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/structs_2.h"
#include "cri/adx_crs.h"
#include "cri/adx_errs.h"
#include "cri/adx_fcch.h"
#include "cri/adx_fini.h"
#include "cri/adx_fs.h"
#include "cri/adx_stmc.h"
#include "cri/cri_adxf_2.h"
#include "cri/sj_3.h"
#include "capcom/memory.h"
#if defined(_WIN32)
#include "cri/string_5.h"
#endif

typedef struct {
    /* 0x000 */ struct _adxf_ptinfo* next;
    /* 0x004 */ Sint32 size;
    /* 0x008 */ Sint32 nfile;
    /* 0x00C */ Uint16 nentry;
    /* 0x00E */ Sint8 type;
    /* 0x00F */ Sint8 rev;
    /* 0x010 */ Sint8 fname[ADXF_FNAME_MAX];
    /* 0x110 */ void* curdir;
    /* 0x114 */ Sint32 ofst;
    /* 0x118 */ Uint16 top;
    Uint16 file_sizes[0];
} ADXF_PTINFO_SMALL;



Sint32 ADXF_CALC_BYTE2SCT(Sint32 bytes);

void adxf_SetCmdHstry(Sint32 cmdid, Sint32 fg, intptr_t prm_0, intptr_t prm_1, intptr_t prm_2);

#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif

void *adxf_ldpt_buf = 0;

Sint32 adxf_ldpt_rdsct = 0;

// src: SF3 src/anniversary/cri/libadxe/adx_fs.c adxf_CloseLdptnwHn
void adxf_CloseLdptnwHn()  {
    ADXF_Close(adxf_ldptnw_hn);
    adxf_ldptnw_hn = NULL;
    adxf_ldptnw_ptid = -1;
    adxf_flno = 0;
    adxf_ldpt_rdsct = 0;
}

const char D_0021BA08[] = "E0041303:illigal parameter 'ptid'.(ADXF_GetPtStat)";
const char D_0021BA40[] = "AFS";
const char D_0021BA48[] = "E0040701:Illigal format(not AFS).(ADXF_GetPtStat)";
const char D_0021BA80[] = "E0040702:Illigal number of file.(ADXF_GetPtStat)";
const char D_0021BAB8[] = "E2122501:AFS file has 128MB or more of inside file.(ADXF_GetPtStat)";

#define READ_BUF_INT32(i)                                                                                              \
    ((((Uint8 *)adxf_ldpt_buf)[((i) * 4) + 0] << 0) | (((Uint8 *)adxf_ldpt_buf)[((i) * 4) + 1] << 8) |                 \
     (((Uint8 *)adxf_ldpt_buf)[((i) * 4) + 2] << 16) | (((Uint8 *)adxf_ldpt_buf)[((i) * 4) + 3] << 24))

/* Matches only in a unit that defines adxf_CloseLdptnwHn above it (as here), and with -g2 on line 1 (without it one
   load of adxf_ptinfo assembles differently). */
// src: DECOMPME 6aCmv.c ADXF_GetPtStatEx (decomp.me/scratch/6aCmv)
Sint32 ADXF_GetPtStatEx(Sint32 ptid)  {
    ADXF_PTINFO *ptinfo;
    Sint32 end;
    Sint32 nsct;
    Sint32 i;
    Uint32 nfile;
    Sint32 *top_rev1;
    Uint16 *top_rev0;
    Sint32 *fsizes_rev1;
    Uint16 *fsizes_rev0;
    Sint32 stat;

    top_rev0 = NULL;
    top_rev1 = NULL;
    fsizes_rev0 = NULL;
    fsizes_rev1 = NULL;
    if (ptid != adxf_ldptnw_ptid) {
        ADXERR_CallErrFunc1(D_0021BA08 /* "E0041303:illigal parameter 'ptid'.(ADXF_GetPtStat)" */);
        return ADXF_ERR_PRM;
    }
    stat = ADXF_GetStat(adxf_ldptnw_hn);
    if (stat != ADXF_STAT_READEND) {
        return stat;
    }
    ptinfo = adxf_ptinfo[ptid];
    if (ptinfo->rev == 1) {
        top_rev1 = &ptinfo->top;
        fsizes_rev1 = ptinfo->file_sizes;
    } else {
        fsizes_rev0 = ((ADXF_PTINFO_SMALL *)ptinfo)->file_sizes;
        top_rev0 = &((ADXF_PTINFO_SMALL *)ptinfo)->top;
    }

    i = 0;
    if (ptinfo->nfile == 0) {
        if (memcmp(&adxf_ldpt_buf[i], D_0021BA40 /* "AFS" */, 3) != 0) {
            ADXERR_CallErrFunc1(D_0021BA48 /* "E0040701:Illigal format(not AFS).(ADXF_GetPtStat)" */);
            adxf_CloseLdptnwHn();
            return ADXF_STAT_ERROR;
        }

        i++;
        if (READ_BUF_INT32(i) > 65536) {
            ADXERR_CallErrFunc1(D_0021BA80 /* "E0040702:Illigal number of file.(ADXF_GetPtStat)" */);
            adxf_CloseLdptnwHn();
            return ADXF_STAT_ERROR;
        }
        nfile = ptinfo->nfile = ptinfo->nentry = READ_BUF_INT32(i);
        if (ptinfo->rev == 1) {
            ptinfo->size = nfile * 4 + 0x120;
        } else {
            ptinfo->size = ((nfile * 2 + 0x11C) / 4) * 4;
        }

        i++;
        if (ptinfo->rev == 1) {
            *top_rev1 = READ_BUF_INT32(i) / 2048;
        } else {
            *top_rev0 = READ_BUF_INT32(i) / 2048;
        }

        i++;
    } else {
        i++;
    }

    end = adxf_ldpt_rdsct * 512;

    for (; i < end; i += 2) {
        if (ptinfo->rev == 1) {
            fsizes_rev1[adxf_flno++] = ADXF_CALC_BYTE2SCT(READ_BUF_INT32(i));
        } else {
            nsct = ADXF_CALC_BYTE2SCT(READ_BUF_INT32(i));
            if (nsct & 0xFFFF0000) {
                /* "E2122501:AFS file has 128MB or more of inside file.(ADXF_GetPtStat)" */
                ADXERR_CallErrFunc1(D_0021BAB8);
                adxf_CloseLdptnwHn();
                return ADXF_STAT_ERROR;
            }
            fsizes_rev0[adxf_flno++] = nsct;
        }
        if (adxf_flno >= ptinfo->nfile) {
            stat = ADXF_STAT_READEND;
            adxf_CloseLdptnwHn();
            break;
        }
    }
    if (i >= end) {
        if (ADXF_ReadNw(adxf_ldptnw_hn, adxf_ldpt_rdsct, adxf_ldpt_buf) < 0) {
            stat = ADXF_STAT_ERROR;
            adxf_CloseLdptnwHn();
        } else {
            stat = adxf_ldptnw_hn->stat;
        }
    }

    return stat;
}

// src: SF3 src/anniversary/cri/libadxe/adx_fs.c ADXF_GetPtStat
Sint32 ADXF_GetPtStat(Sint32 ptid)  {
    return ADXF_GetPtStatEx(ptid);
}

#if defined(TARGET_PS2)
#else

Sint32 ADXF_GetPtStatEx(Sint32 ptid);

#endif
#if defined(TARGET_PS2)
#else
#endif

ADXF adxf_AllocAdxFs();

const char D_0021BB00[] = "E02111001:can't create stm handle (adxf_CreateAdxFs)";

// src: SF3 src/anniversary/cri/libadxe/adx_fs.c adxf_CreateAdxFs
ADXF adxf_CreateAdxFs()  {
    ADXF adxf;
    ADXSTM stm;

    adxf = adxf_AllocAdxFs();

    if (adxf == NULL) {
        return NULL;
    }

    stm = ADXSTM_Create(NULL, 0x100);
    adxf->stm = stm;

    if (stm == NULL) {
        ADXERR_CallErrFunc1(D_0021BB00 /* "E02111001:can't create stm handle (adxf_CreateAdxFs)" */);
        return NULL;
    }

    adxf->stat = ADXF_STAT_STOP;
    adxf->rqrdsct = 0x200;
    adxf->used = 1;
    adxf->rdstpos = 0;
    adxf->rqsct = 0;
    adxf->rdsct = 0;
    adxf->sjflag = 0;
    adxf->sj = NULL;
    adxf->stopnw_flg = 0;

    return adxf;
}

// src: SF3 src/anniversary/cri/libadxe/adx_fs.c adxf_SetAfsFileInfo
Sint32 adxf_SetAfsFileInfo(ADX_FS* adxf, Sint32 ptid, Sint32 flid)  {
    Char8 fname[256];
    void* dir;
    Sint32 ofst;
    Sint32 fnsct;

    if (ADXF_GetFnameRangeEx(ptid, flid, fname, &dir, &ofst, &fnsct) < 0) {
        return ADXF_ERR_PRM;
    }

    adxf->ofst = ofst;
    adxf->dir = dir;
    adxf->unk38 = ADXF_GetFnameFromPt(ptid);
    adxf->skpos = 0;
    adxf->unk40 = fnsct;
    adxf->unk3C = ofst;

    ADXSTM_BindFile(adxf->stm, adxf->unk38, adxf->dir, adxf->unk3C, adxf->unk40);

    if (ADXSTM_GetStat(adxf->stm) == 4) {
        ADXSTM_ReleaseFile(adxf->stm);
        return ADXF_ERR_FATAL;
    }

    adxf->fnsct = fnsct;
    adxf->fsize = fnsct << 11;
    return ADXF_ERR_OK;
}

// src: SF3 src/anniversary/cri/libadxe/adx_fs.c ADXF_OpenAfs
ADXF ADXF_OpenAfs(Sint32 ptid, Sint32 flid)  {
    ADXF adxf;

    adxf_SetCmdHstry(ADXF_CMD_OPEN_AFS, 0, (intptr_t)ptid, (intptr_t)flid, -1);
    adxf = adxf_CreateAdxFs();

    if ((adxf != NULL) && (adxf_SetAfsFileInfo(adxf, ptid, flid) < 0)) {
        ADXF_Close(adxf);
        adxf = NULL;
    }

    adxf_SetCmdHstry(ADXF_CMD_OPEN_AFS, 1, (intptr_t)ptid, (intptr_t)flid, -1);
    return adxf;
}

void ADXF_Close(ADXF adxf);

#if defined(TARGET_PS2)
#else
#endif

Sint32 ADXF_ReadNw(ADXF adxf, Sint32 nsct, void* buf);

#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif

Sint32 ADXF_GetStat(ADXF adxf);

Sint32 ADXF_GetFnameRangeEx(Sint32 ptid, Sint32 flid, Char8* fname, void** dir, Sint32* ofst, Sint32* fnsct);

Char8* ADXF_GetFnameFromPt(Sint32 ptid);

#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif
