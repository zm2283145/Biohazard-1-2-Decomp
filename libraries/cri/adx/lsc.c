// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > lsc.c */
/* CRI LSC: a list of up to 16 files that are streamed one after another without a gap.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/lsc.c. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/lsc.h"
#include "cri/string_2.h"
#include "libc/newlib_stdio.h"

enum LscStmStat {
    LSC_STM_STAT_WAIT = 0,
    LSC_STM_STAT_READ = 1,
    LSC_STM_STAT_END = 2
};

typedef struct LscCrs {
    int word[4];
} LscCrs;

void LSC_LockCrs(LscCrs *crs);
void LSC_UnlockCrs(LscCrs *crs);
LscObj *lsc_Alloc(void);
extern char D_0021EF88[];
extern char D_0021EFB8[];

LscStatFunc lsc_stat_func = 0;

void *lsc_stat_usr = 0;

LscErrFunc lsc_err_func __attribute__((aligned(8))) = 0;

char D_0021F010[40] = {
    "\105\060\060\061\061\072\040\111\154\154\151\147\141\154\040\160\141\162\141\155"
    "\145\164\145\162\040\146\156\141\155\145\075\045\163\012"
};

char D_0021F080[40] = {
    "\105\060\060\061\060\072\040\111\154\154\151\147\141\154\040\160\141\162\141\155"
    "\145\164\145\162\040\155\151\156\075\045\144\012"
};

char D_0021F0D8[64] = "E0013: '%s' is different from entry file name.(LSC_ExecServer)\n";

char D_0021F118[24] = "E0007: lsc->fp=NULL\n";

char D_0021F058[40] = "E0012: Can not find stream ID =%d\n";

/* Takes a free list that feeds the stream joint sj; reading goes on when its data falls under 80% of its size. 0 on
   an error. */
// src: DW4 src/cri/lsc.c LSC_Create
LscObj *LSC_Create(SfdSj *sj) {
    LscCrs crs;
    LscObj *lsc;
    int size;
    int i;

    if (sj == 0) {
        LSC_CallErrFunc(D_0021EF88 /* "E0001: Illigal parameter=sj (LSC_Create)\n" */);
        return 0;
    }
    LSC_LockCrs(&crs);
    lsc = lsc_Alloc();
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFB8 /* "E0002: Not enough instance (LSC_Create)\n" */);
    } else {
        lsc->stat = LSC_STAT_STOP;
        lsc->sj = sj;
        size = sj->vtbl->getNumData(sj, SJ_LIN_FREE) + sj->vtbl->getNumData(sj, SJ_LIN_DATA);
        lsc->flow_max = size;
        lsc->flow_min = size * 8 / 10;
        for (i = LSC_MAX_STM - 1; i >= 0; i--) {
            lsc->stms[i].stat = LSC_STM_STAT_WAIT;
        }
        lsc->used = 1;
    }
    LSC_UnlockCrs(&crs);
    return lsc;
}

/* Stops a list and gives it back. */
// src: DW4 src/cri/lsc.c LSC_Destroy
void LSC_Destroy(LscObj *lsc) {
    if (lsc != 0) {
        LSC_Stop(lsc);
        lsc->used = 0;
        memset(lsc, 0, sizeof(LscObj));
    }
}

/* Sets the ADX stream that reads the list's files. */
// src: DW4 src/cri/lsc.c LSC_SetStmHndl
void LSC_SetStmHndl(LscObj *lsc, void *stm) {
    lsc->stm = stm;
}

/* Puts a whole file at the end of the list; returns its number, -1 on an error. */
// src: DW4 src/cri/lsc.c LSC_EntryFname
int LSC_EntryFname(LscObj *lsc, const char *fname) {
    return LSC_EntryFileRange(lsc, fname, 0, 0, 0xFFFFF);
}

extern char D_0021EFE8[];
extern char D_0021F010[];

/* Puts nsct sectors of a file, from ofst on, at the end of the list; returns its number, -1 on an error. The list
   keeps only the pointer to the name, with the sum of its letters to notice a change. */
// src: DW4 src/cri/lsc.c LSC_EntryFileRange
int LSC_EntryFileRange(LscObj *lsc, const char *fname, void *dir, int ofst, int nsct) {
    LscStm *stm;
    int last;
    unsigned int len;
    unsigned int i;
    int prev;
    int id;

    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return -1;
    }
    if (lsc->nstm >= LSC_MAX_STM) {
        return -1;
    }
    if (fname == 0) {
        LSC_CallErrFunc(D_0021F010 /* "E0011: Illigal parameter fname=%s\n" */, fname);
        return -1;
    }
    last = (lsc->wpos + LSC_MAX_STM - 1) % LSC_MAX_STM;
    stm = &lsc->stms[lsc->wpos];
    stm->fname = fname;
    prev = lsc->stms[last].id;
    id = 0;
    if (prev != 0x7FFFFFFF) {
        id = prev + 1;
    }
    stm->id = id;
    len = strlen(fname);
    stm->fname_sum = 0;
    for (i = 0; i < len; i++) {
        stm->fname_sum += (unsigned char)fname[i];
    }
    stm->ofst = ofst;
    stm->nsct = nsct;
    stm->rdsct = 0;
    stm->stat = LSC_STM_STAT_WAIT;
    stm->dir = dir;
    lsc->wpos = (lsc->wpos + 1) % LSC_MAX_STM;
    lsc->nstm++;
    if (lsc->stat == LSC_STAT_WAIT) {
        lsc->stat = LSC_STAT_EXEC;
    }
    return id;
}

/* Empties a stopped list. */
// src: DW4 src/cri/lsc.c LSC_ResetEntry
void LSC_ResetEntry(LscObj *lsc) {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return;
    }
    if (lsc->stat == LSC_STAT_STOP) {
        lsc->wpos = 0;
        lsc->rpos = 0;
        lsc->nstm = 0;
    }
}

/* Starts a list from the beginning; an empty one waits for its first file. */
// src: DW4 src/cri/lsc.c LSC_Start
void LSC_Start(LscObj *lsc) {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return;
    }
    if (lsc->stat != LSC_STAT_STOP) {
        LSC_Stop(lsc);
    }
    if (lsc->nstm > 0) {
        lsc->stat = LSC_STAT_EXEC;
    } else {
        lsc->stat = LSC_STAT_WAIT;
    }
}

/* Stops a list, the read that is running included, and empties it. */
// src: DW4 src/cri/lsc.c LSC_Stop
void LSC_Stop(LscObj *lsc) {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return;
    }
    if (lsc->stat != LSC_STAT_STOP) {
        lsc->stat = LSC_STAT_STOP;
        if (lsc->stm != 0 && lsc->reading == 1) {
            ADXSTM_Stop(lsc->stm);
            lsc->reading = 0;
        }
        lsc->stm_size = 0;
        LSC_ResetEntry(lsc);
        lsc->errcnt = 0;
    }
}

extern char D_0021F058[];

/* Whether file number id waits, is being read or is done (LSC_STM_STAT_*); -1 on an error. */
// src: DW4 src/cri/lsc.c LSC_GetStmStat
int LSC_GetStmStat(LscObj *lsc, int id) {
    int i;

    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return -1;
    }
    for (i = 0; i < LSC_MAX_STM; i++) {
        if (lsc->stms[i].id == id) {
            break;
        }
    }
    if (i == LSC_MAX_STM) {
        LSC_CallErrFunc(D_0021F058 /* "E0012: Can not find stream ID =%d\n" */, id);
        return -1;
    }
    return lsc->stms[i].stat;
}

/* How many sectors of file number id have been read; 0 on an error. */
// src: DW4 src/cri/lsc.c LSC_GetStmRdSct
int LSC_GetStmRdSct(LscObj *lsc, int id) {
    int i;

    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return 0;
    }
    for (i = 0; i < LSC_MAX_STM; i++) {
        if (lsc->stms[i].id == id) {
            break;
        }
    }
    if (i == LSC_MAX_STM) {
        LSC_CallErrFunc(D_0021F058 /* "E0012: Can not find stream ID =%d\n" */, id);
        return 0;
    }
    return lsc->stms[i].rdsct;
}

extern char D_0021F080[];

/* Sets how little data may be left before reading goes on. */
// src: DW4 src/cri/lsc.c LSC_SetFlowLimit
void LSC_SetFlowLimit(LscObj *lsc, int min) {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return;
    }
    if (min < 0 || lsc->flow_max < min) {
        LSC_CallErrFunc(D_0021F080 /* "E0010: Illigal parameter min=%d\n" */, min);
        return;
    }
    lsc->flow_min = min;
}

/* How little data may be left before reading goes on; -1 on an error. */
// src: DW4 src/cri/lsc.c LSC_GetFlowLimit
int LSC_GetFlowLimit(LscObj *lsc) {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return -1;
    }
    return lsc->flow_min;
}

extern LscStatFunc lsc_stat_func;
void *lsc_stat_obj = 0;
extern void *lsc_stat_usr;
extern LscErrFunc lsc_err_func;
void *lsc_err_obj = 0;
char lsc_err_msg[256] = {0};

/* Registers the function called when a list has run out of files, with its two arguments; 0 takes it out. */
// src: DW4 src/cri/lsc.c LSC_EntryChgStatFunc
void LSC_EntryChgStatFunc(LscStatFunc func, void *obj, void *usr) {
    if (func == 0) {
        lsc_stat_func = 0;
        lsc_stat_obj = 0;
        lsc_stat_usr = 0;
        return;
    }
    lsc_stat_func = func;
    lsc_stat_obj = obj;
    lsc_stat_usr = usr;
}

/* Calls the function for a list that has run out of files. */
// src: DW4 src/cri/lsc.c LSC_CallStatFunc
void LSC_CallStatFunc(void) {
    if (lsc_stat_func != 0) {
        lsc_stat_func(lsc_stat_obj, lsc_stat_usr);
    }
}

/* With 1, each file goes back to the end of the list when it is done. */
// src: DW4 src/cri/lsc.c LSC_SetLpFlg
void LSC_SetLpFlg(LscObj *lsc, int loop) {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return;
    }
    lsc->loop = loop;
}

/* Holds off other threads while a list is taken; crs is not used. */
// src: DW4 src/cri/lsc.c LSC_LockCrs
void LSC_LockCrs(LscCrs *crs) {
    /* match: the do/while keeps the call; without it the compiler jumps to SJCRS_Lock instead. */
    do {
        SJCRS_Lock();
    } while (0);
}

/* Lets other threads go on. */
// src: DW4 src/cri/lsc.c LSC_UnlockCrs
void LSC_UnlockCrs(LscCrs *crs) {
    SJCRS_Unlock();
}

/* Registers the error function and its argument; 0 takes it out. */
// src: DW4 src/cri/lsc.c LSC_EntryErrFunc
void LSC_EntryErrFunc(LscErrFunc func, void *obj) {
    if (func == 0) {
        lsc_err_func = 0;
        lsc_err_obj = 0;
        return;
    }
    lsc_err_func = func;
    lsc_err_obj = obj;
}

/* Formats an error message and hands it to the registered error function. */
// src: DW4 src/cri/lsc.c LSC_CallErrFunc
void LSC_CallErrFunc(const char *format, ...) {
    va_list args;

    va_start(args, format);
    vsprintf(lsc_err_msg, format, args);
    va_end(args);
    if (lsc_err_func != 0) {
        lsc_err_func(lsc_err_obj, lsc_err_msg);
    }
}

/* Empty in this build. */
// src: DW4 src/cri/lsc.c lsc_EntrySvrInt
void lsc_EntrySvrInt(void) {
}

/* Empty in this build. */
// src: DW4 src/cri/lsc.c lsc_DeleteSvrInt
void lsc_DeleteSvrInt(void) {
}

extern char D_0021F0D8[]; /* "E0013: '%s' is different from entry file name.(LSC_ExecServer)\n" */

/* The next file waits: opens it on the list's stream and starts reading, unless its name has changed since it was
   entered. */
// src: DW4 src/cri/lsc.c lsc_StatWait
void lsc_StatWait(LscObj *lsc) {
    LscStm *stm = &lsc->stms[lsc->rpos];
    const char *fname;
    unsigned int len;
    unsigned int i;
    int sum;

    if (lsc->nstm <= 0) {
        return;
    }
    ADXSTM_StopNw(lsc->stm);
    ADXSTM_ReleaseFileNw(lsc->stm);
    fname = stm->fname;
    len = strlen(fname);
    sum = 0;
    for (i = 0; i < len; i++) {
        sum += (unsigned char)fname[i];
    }
    if (sum != stm->fname_sum) {
        LSC_CallErrFunc(D_0021F0D8, stm->fname);
        return;
    }
    ADXSTM_BindFileNw(lsc->stm, stm->fname, stm->dir, stm->ofst, stm->nsct);
    ADXSTM_SetEos(lsc->stm, stm->nsct);
    lsc->stm_size = stm->nsct;
    stm->rdsct = 0;
    lsc->reading = 0;
    ADXSTM_SetBufSize(lsc->stm, lsc->flow_min, lsc->flow_max);
    ADXSTM_Seek(lsc->stm, 0);
    ADXSTM_Start(lsc->stm);
    lsc->reading = 1;
    stm->stat = LSC_STM_STAT_READ;
}

/* The file is done: goes to the next one, reports an empty list, and enters the file again when the list loops. */
// src: DW4 src/cri/lsc.c lsc_EndStm
void lsc_EndStm(LscObj *lsc) {
    const char *fname = 0;
    void *dir = 0;
    int ofst = 0;
    int nsct = 0;
    LscStm *stm;

    if (lsc->stm == 0) {
        return;
    }
    if (lsc->loop == 1) {
        stm = &lsc->stms[lsc->rpos];
        fname = stm->fname;
        dir = stm->dir;
        ofst = stm->ofst;
        nsct = stm->nsct;
    }
    lsc->rpos = (lsc->rpos + 1) % LSC_MAX_STM;
    if (--lsc->nstm <= 0) {
        LSC_CallStatFunc();
        lsc->stat = LSC_STAT_WAIT;
    }
    if (lsc->loop == 1) {
        LSC_EntryFileRange(lsc, fname, dir, ofst, nsct);
    }
}

extern char D_0021F118[];

/* The file is being read: notes how far, when it is done, or a read error. */
// src: DW4 src/cri/lsc.c lsc_StatRead
void lsc_StatRead(LscObj *lsc) {
    LscStm *stm;
    int stat;

    if (lsc->stm == 0) {
        LSC_CallErrFunc(D_0021F118 /* "E0007: lsc->fp=NULL\n" */);
        return;
    }
    stm = &lsc->stms[lsc->rpos];
    stat = ADXSTM_GetStat(lsc->stm);
    if (stat == ADXSTM_STAT_ERROR) {
        lsc->stat = LSC_STAT_ERROR;
    } else if (stat == ADXSTM_STAT_READ) {
        stm->rdsct = ADXSTM_Tell(lsc->stm);
    } else if (stat == ADXSTM_STAT_READEND) {
        stm->rdsct = lsc->stm_size;
        stm->stat = LSC_STM_STAT_END;
    }
}

/* One server step of a running list that is not paused. */
// src: DW4 src/cri/lsc.c lsc_ExecHndl
void lsc_ExecHndl(LscObj *lsc) {
    if (lsc->pause != 1 && lsc->stat == LSC_STAT_EXEC && lsc->nstm > 0) {
        if (lsc->stms[lsc->rpos].stat == LSC_STM_STAT_READ) {
            lsc_StatRead(lsc);
        }
        if (lsc->stms[lsc->rpos].stat == LSC_STM_STAT_END) {
            lsc_EndStm(lsc);
        }
        if (lsc->stms[lsc->rpos].stat == LSC_STM_STAT_WAIT) {
            lsc_StatWait(lsc);
        }
    }
}
