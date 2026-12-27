// cc: ee-gcc2.96 -O2 -G0 -g2 -fdata-sections
/* FILE 2 ONLY | libraries > cri > adx > adxf_LoadPtBothNw_f2.c */
/* CRI ADXF files: starting to load a partition (an AFS archive's file table).
   From a matched decomp.me scratch (decomp.me/scratch/ngNls). */
#define NULL 0
#define ADXF_ERR_FATAL (-1)
#define ADXF_ERR_PRM (-3)
#define ADXF_FNAME_MAX (256)
#define ADXF_ERR_OK (0)

typedef unsigned int size_t;
typedef char s8;
typedef char Sint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
typedef signed int Sint32;
typedef char Char8;
typedef struct SJ_OBJ *SJ;
typedef struct ADXSTM_OBJ *ADXSTM;

typedef struct _adx_fs {
    Sint8 used;
    Sint8 stat;
    Sint8 sjflag;
    Sint8 stopnw_flg;
    ADXSTM stm;
    SJ sj;
    Sint32 fnsct;
    Sint32 fsize;
    Sint32 skpos;
    Sint32 rdstpos;
    Sint32 rqsct;
    Sint32 rdsct;
    Sint8 *buf;
    Sint32 bsize;
    Sint32 rqrdsct;
    Sint32 ofst;
    void *dir;
    const Char8 *unk38;
    Sint32 unk3C;
    Sint32 unk40;
} ADX_FS;

typedef ADX_FS *ADXF;

typedef struct _adxf_ptinfo {
    struct _adxf_ptinfo *next;
    Sint32 size;
    Sint32 nfile;
    Uint16 nentry;
    Sint8 type;
    Sint8 rev;
    Sint8 fname[256];
    void *curdir;
    Sint32 ofst;
    Sint32 top;
} ADXF_PTINFO;

extern ADXF_PTINFO *adxf_ptinfo[256];
extern ADXF adxf_ldptnw_hn;
extern Sint32 adxf_ldptnw_ptid;
extern Sint32 adxf_flno;
extern void* adxf_ldpt_buf;
extern Sint32 adxf_ldpt_rdsct;

void ADXERR_CallErrFunc1(s8 *);
ADXF ADXF_Open(Char8 *fname, void *atr);
ADXF ADXF_OpenAfs(Sint32 ptid, Sint32 flid);
void ADXF_Close(ADXF adxf);
Sint32 ADXF_ReadNw(ADXF adxf, Sint32 nsct, void *buf);
Sint32 ADXF_GetFnameRangeEx(Sint32 ptid, Sint32 flid, Char8 *fname, void **dir, Sint32 *ofst, Sint32 *fnsct);
extern void *memset(void *s, int c, size_t n);
Sint32 adxf_ChkPrmPt(Uint32 ptid, void *ptinfo);

char D_0021B950[48] = "E1110701:'tmpbuf' is null.(load partition)";

char D_0021B980[40] = "E1110702:'tbsize' <= 0.(load partition)";

char D_0021B9A8[48] = "E0042401:multi-load partition.(load partition)";

char D_0021B9D8[48] = "E9040804:can't open file.(load partition)";

/* Starts loading partition ptid into ptinfo, from the file fname or, when it is NULL, from file arg2 of partition
   arg1. The file table is read through tmpbuf, tbsize bytes. 0, or an error code when an argument is wrong, another
   load is running or the file does not open. */
// src: DECOMPME ngNls.c adxf_LoadPtBothNw
Sint32 adxf_LoadPtBothNw(Sint32 ptid, Sint32 arg1, Sint32 arg2, Char8* fname, void* dir, void* ptinfo, void* tmpbuf,
                         Sint32 tbsize, Sint32 rev) {
    Sint32 ofst;
    Sint32 fnsct;
    ADXF_PTINFO* _ptinfo = ptinfo;
    Sint32 err;

    if (tmpbuf == NULL) {
        ADXERR_CallErrFunc1(D_0021B950 /* "E1110701:'tmpbuf' is null.(load partition)" */);
        return ADXF_ERR_PRM;
    }

    if (tbsize <= 0) {
        ADXERR_CallErrFunc1(D_0021B980 /* "E1110702:'tbsize' <= 0.(load partition)" */);
        return ADXF_ERR_PRM;
    }

    err = adxf_ChkPrmPt(ptid, _ptinfo);

    if (err < 0) {
        return err;
    }

    if (adxf_ldptnw_ptid >= 0) {
        ADXERR_CallErrFunc1(D_0021B9A8 /* "E0042401:multi-load partition.(load partition)" */);
        return ADXF_ERR_FATAL;
    }

    adxf_ldptnw_ptid = ptid;
    adxf_flno = 0;
    memset(_ptinfo, 0, sizeof(ADXF_PTINFO));
    adxf_ptinfo[ptid] = _ptinfo;
    _ptinfo->next = NULL;

    if (fname == NULL) {
        adxf_ldptnw_hn = ADXF_OpenAfs(arg1, arg2);

        if (adxf_ldptnw_hn == NULL) {
            ADXERR_CallErrFunc1(D_0021B9D8 /* "E9040804:can't open file.(load partition)" */);
            return ADXF_ERR_FATAL;
        }

        err = ADXF_GetFnameRangeEx(arg1, arg2, _ptinfo->fname, &dir, &ofst, &fnsct);

        if (err < 0) {
            return err;
        }

        _ptinfo->ofst = ofst;
    } else {
        adxf_ldptnw_hn = ADXF_Open(fname, dir);

        if (adxf_ldptnw_hn == NULL) {
            ADXERR_CallErrFunc1(D_0021B9D8 /* "E9040804:can't open file.(load partition)" */);
            return ADXF_ERR_FATAL;
        }

        strncpy(_ptinfo->fname, fname, ADXF_FNAME_MAX);
    }

    _ptinfo->type = 0;
    _ptinfo->rev = rev;
    _ptinfo->curdir = dir;
    adxf_ldpt_buf = tmpbuf;
    adxf_ldpt_rdsct = tbsize / 2048;
    err = ADXF_ReadNw(adxf_ldptnw_hn, adxf_ldpt_rdsct, adxf_ldpt_buf);

    if (err < 0) {
        ADXF_Close(adxf_ldptnw_hn);
        return err;
    }

    _ptinfo->nfile = 0;
    return ADXF_ERR_OK;
}
