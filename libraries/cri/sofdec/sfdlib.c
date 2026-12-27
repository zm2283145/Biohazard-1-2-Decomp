// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sfdlib.c */
/* CRI Sofdec library: its data, ending it and the error records.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c. */
#define sfbuf_Init SFBUF_Init
#define sfd_FinishOther sflib_FinishCs
#include "cri/adx_ps2.h"
#include "cri/mcp.h"
#include "cri/mps_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

extern int SFPLY_cond_dfl[100];
SfdPly *sfd_cur_hn __attribute__((aligned(8))) = 0;
SfdLibInf sfd_lib = {0};

void sfd_ClearSvrCnt(SfdLibInf *lib);
void sfd_InitErr(SfdErrInf *err);
void sfd_FinishSj(void);
void sfd_FinishModules(void);
void sfd_FinishOther(void);

char cri_sfd_version[80] = {
    10, 67, 82, 73, 32, 83, 70, 68, 47, 80, 83, 50, 69, 69, 32, 86, 101, 114, 46, 49, 46, 56, 54, 50, 32,
    66, 117, 105, 108, 100, 58, 74, 117, 108, 32, 50, 57, 32, 50, 48, 48, 51, 32, 49, 53, 58, 49, 51, 58,
    51, 53, 10, 0, 65, 112, 112, 101, 110, 100, 58, 32, 71, 67, 67, 50, 48, 57, 54, 32, 83, 67, 69, 50, 56,
    48, 48, 10, 0, 0, 0,
};

/* The library's version text. */
// src: DW4 src/cri/sfdlib.c SFD_GetVersionStr
char *SFD_GetVersionStr(void) {
    return cri_sfd_version;
}

/* Sets up the library's data: the default conditions, no handles, the clock, the buffers and the elements. */
/* match: long, as the header has SFD_Init, which passes it on; returning SFTRN_Init's int as int makes the last call a
   jump. */
// src: DW4 src/cri/sfdlib.c sfd_InitLib
long sfd_InitLib(SfdInitPrm *prm) {
    SfdLibInf *lib = &sfd_lib;
    int i;

    UTY_MemsetDword(lib, 0, sizeof(SfdLibInf) / 4);
    MEM_Copy((char *)lib->cond, (char *)SFPLY_cond_dfl, sizeof(lib->cond));
    lib->prm = *prm;
    lib->sysStat = 0;
    sfd_InitErr(&lib->err);
    SFTIM_Init(&lib->tim, prm->vrate);
    sfbuf_Init(&lib->buf);
    sfd_ClearSvrCnt(lib);
    for (i = 7; i >= 0; i--) {
        lib->hn[i] = 0;
    }
    return SFTRN_Init(&sfd_lib.trn, prm->modules);
}

/* Clears the server counts. */
// src: DW4 src/cri/sfdlib.c sfd_ClearSvrCnt
void sfd_ClearSvrCnt(SfdLibInf *lib) {
    SfdSvrCnt *svr = &lib->svr;

    svr->cnt = 0;
    svr->busy = 0;
}

/* Destroys the handles still open and shuts the library down; returns the transfer part's error, else the last
   destroy's result. */
// src: DW4 src/cri/sfdlib.c SFD_Finish
int SFD_Finish(void) {
    int i;
    SfdPly **hn = sfd_lib.hn;
    int ret = 0;
    int err;

    for (i = 7; i >= 0; i--) {
        if (*hn != 0) {
            ret = SFD_Destroy(*hn);
        }
        hn++;
    }
    SFTIM_Finish(&sfd_lib.tim);
    SFBUF_Finish(&sfd_lib.buf);
    err = SFTRN_Finish(&sfd_lib.trn);
    sfd_FinishOther();
    sfd_FinishModules();
    sfd_FinishSj();
    if (err != 0) {
        return err;
    }
    return ret;
}

/* A new error record is a clear one. */
// src: DW4 src/cri/sfdlib.c sfd_InitErr
void sfd_InitErr(SfdErrInf *err) {
    sfd_ClearErr(err);
}

/* Clears an error record. */
// src: DW4 src/cri/sfdlib.c sfd_ClearErr
void sfd_ClearErr(SfdErrInf *err) {
    err->func = 0;
    err->obj = 0;
    err->code = 0;
    err->errcnt = 0;
    err->rcvcnt = 0;
}

/* Keeps the first error of a record and calls its function for each. */
// src: DW4 src/cri/sfdlib.c sfd_RecordError
void sfd_RecordError(SfdErrInf *err, int code) {
    if (err->code == 0) {
        err->code = code;
    }
    if (code != 0 && err->func != 0) {
        err->func(err->obj, code);
    }
}

/* Sets an error record's function. */
// src: DW4 src/cri/sfdlib.c sfd_SetErrFn
void sfd_SetErrFn(SfdErrInf *err, SfdErrFn func, void *obj) {
    err->func = func;
    err->obj = obj;
}

/* 0 for a handle in use, else -1; the handle is kept as the last one checked. */
// src: DW4 src/cri/sfdlib.c SFLIB_CheckHn
int SFLIB_CheckHn(void *sfd) {
    SfdPly *hn = sfd;
    sfd_cur_hn = hn;
    if (hn == 0) {
        return -1;
    }
    return hn->stat != 0 ? 0 : -1;
}

/* Starts the ring buffer stream joints. */
// src: DW4 src/cri/sfdlib.c sfd_InitSj
void sfd_InitSj(int size) {
    SJRBF_Init();
}

/* Ends the ring buffer stream joints. */
// src: DW4 src/cri/sfdlib.c sfd_FinishSj
void sfd_FinishSj(void) {
    SJRBF_Finish();
}

/* Waits for the next vertical sync and lets the idle thread run meanwhile; the same code as sfd_InitModules, the name
   in DW4's file. */
// src: DW4 src/cri/sfdlib.c sfd_InitModules
void ADXM_WaitVsync(void) {
    ADXPS2_ResumeIdleThrd();
    ADXPS2_SleepMainThrd();
}

/* Ends the header part. */
// src: DW4 src/cri/sfdlib.c sfd_FinishModules
void sfd_FinishModules(void) {
    SFHDS_Finish();
}
