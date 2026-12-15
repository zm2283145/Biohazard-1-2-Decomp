// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
/* FILE 2 ONLY | libraries > cri > adx > func_0013D080_f2.c */
/* CRI LSC stream lists: the flow limit.
   From a matched decomp.me scratch (decomp.me/scratch/bJRyR). */
#define NULL	((void *)0)

typedef signed char Sint8;
typedef signed short Sint16;
typedef signed int Sint32;
typedef char Char8;
typedef struct SJ_OBJ *SJ;
typedef void *LSC_FP;

typedef struct {
	Sint8 *data;
	Sint32 len;
} SJCK;

typedef struct _lsc_sinfo { /* 0x20 bytes */
    Sint32 sid;
    const Char8 *fname;
    Sint32 unk8;
    void *dir;
    Sint32 ofst;
    Sint32 fsct;
    Sint32 stat;
    Sint32 rdsct;
} LSC_SINFO;

typedef struct _lsc_obj {
    Sint8       used;
    Sint8       stat;
    Sint8       rdflg;
    Sint8       lpflg;
    Sint8       pause;
    Sint8       rsv1;
    Sint16      rsv2;
    SJ          sj;
    SJCK        ck;
    Sint32      bufmin;
    Sint32      bsize;
    Sint32      wpos;
    Sint32      rpos;
    Sint32      nstm;
    LSC_FP      fp;
    Sint32      fsct;
    Sint32      reqsct;
    Sint32      errcnt;
    LSC_SINFO   sinfo[16];
} LSC_OBJ;

typedef LSC_OBJ *LSC;

extern char D_0021EFE8[];

void LSC_CallErrFunc(const Char8* msg, ...);

/* The list's lower flow limit (bufmin). -1, after an error report, when the list is NULL. */
// src: DECOMPME bJRyR.c LSC_GetFlowLimit
Sint32 LSC_GetFlowLimit(LSC lsc) {
    if (lsc == NULL) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return -1;
    }

    return lsc->bufmin;
}
