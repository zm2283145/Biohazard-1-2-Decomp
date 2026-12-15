// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxstm_scan3.c */
/* CRI ADX file streams (ADXSTM): taking a handle on an open file, and the server step of a stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c. */
/* likely: adxstmf_stat_exec (high; DW4's code calls it here) */
#define adxstmf_stat_exec service_CRI_file_stream_read_completion_and_reserve_next_sector_chunk_candidate
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/svm.h"
#include "cri/adxcrs.h"
#include "cri/adxerrs.h"

extern int adxstmf_nrml_ofst;
extern int adxstmf_nrml_num;
extern int adxstmf_rtim_ofst;
extern int adxstmf_rtim_num;
extern AdxStmObj adxstmf_obj[ADXSTM_MAX_OBJ];
extern char D_0021CA90[]; /* "E02110501 adxstmf_stat_exec: can't open " */

void adxstmf_stat_exec(AdxStmObj *stm);

/* Fills in a stream handle for the fsize bytes of fd from sector fofst, read into sj; the end is the byte count in
   sectors, rounded up. */
// src: DW4 src/cri/adxstm.c ADXSTMF_SetupHandleMember
void ADXSTMF_SetupHandleMember(AdxStmObj *stm, CvFsHandle *fd, int fofst, int fsize, SfdSj *sj) {
    int nsct;
    int n;

    ADXCRS_Lock();
    stm->sj = sj;
    stm->fd = fd;
    stm->fofst = fofst;
    stm->fsize = fsize;
    stm->reqrdsct = 0x200;
    stm->maxsct = ADXSTM_NO_MAXSCT;
    stm->stat = ADXSTM_STAT_STOP;
    stm->rdflg = 0;
    stm->curpos = 0;
    nsct = fsize / ADXSTM_SCT_LEN;
    stm->eos = nsct;
    if (fsize - nsct * ADXSTM_SCT_LEN > 0) {
        stm->eos = nsct + 1;
    }
    if (stm->sj != 0) {
        n = sj->vtbl->getNumData(sj, 0);
        n += sj->vtbl->getNumData(sj, 1);
        stm->buflen = n;
        stm->maxrdsz = n;
        stm->minrdsz = n;
    }
    stm->used = 1;
    stm->pause = 0;
    ADXCRS_Unlock();
}

/* Takes the first free normal stream (not a real-time one) and sets it up to read part of an open file into sj. 0
   when none is free. */
// src: DW4 src/cri/adxstm.c ADXSTMF_CreateCvfs
AdxStmObj *ADXSTMF_CreateCvfs(CvFsHandle *fd, int fofst, int fsize, SfdSj *sj) {
    AdxStmObj *stm;
    int i;

    stm = 0;
    for (i = 0; i < adxstmf_nrml_num; i++) {
        stm = &adxstmf_obj[adxstmf_nrml_ofst + i];
        if (stm->used == 0) {
            break;
        }
    }
    if (i == adxstmf_nrml_num) {
        return 0;
    }
    ADXSTMF_SetupHandleMember(stm, fd, fofst, fsize, sj);
    return stm;
}

/* As ADXSTMF_CreateCvfs, with a real-time stream. */
// src: DW4 src/cri/adxstm.c ADXSTMF_CreateCvfsRt
AdxStmObj *ADXSTMF_CreateCvfsRt(CvFsHandle *fd, int fofst, int fsize, SfdSj *sj) {
    AdxStmObj *stm = 0;
    int i;

    for (i = 0; i < adxstmf_rtim_num; i++) {
        stm = &adxstmf_obj[adxstmf_rtim_ofst + i];
        if (stm->used == 0) {
            break;
        }
    }
    if (i == adxstmf_rtim_num) {
        return 0;
    }
    ADXSTMF_SetupHandleMember(stm, fd, fofst, fsize, sj);
    return stm;
}

/* The server's step for one stream handle: carries out the requested stop, close, open (finding the file's size
   and clipping the range to it) and start, and reads while the handle is reading. */
// src: DW4 src/cri/adxstm.c ADXSTMF_ExecHndl
void ADXSTMF_ExecHndl(AdxStmObj *stm) {
    CvFsHandle *fd;
    int nsct;
    int nbyte;

    if (stm->rdflg == 0) {
        if (stm->stop_req == 1) {
            stm->stop_req = 0;
            if (stm->start_req == 0) {
                stm->stat = ADXSTM_STAT_STOP;
            }
        }
        if (stm->close_req == 1) {
            fd = stm->fd;
            if (fd != 0) {
                stm->fd = 0;
                cvFsClose(fd);
            }
            stm->close_req = 0;
            stm->opened = 0;
        }
        SVM_Lock();
        if (stm->open_req == 1) {
            stm->opened = 1;
            SVM_Unlock();
            if (stm->fd == 0) {
                stm->fd = cvFsOpen(stm->fname, stm->dir, 0);
                if (stm->fd == 0) {
                    ADXERR_CallErrFunc2(D_0021CA90, stm->fname);
                    stm->stat = ADXSTM_STAT_ERROR;
                    stm->opened = 0;
                    stm->open_req = 0;
                    return;
                }
                cvFsSeek(stm->fd, 0, 2);
                nsct = cvFsTell(stm->fd);
                nbyte = nsct << 11;
                cvFsSeek(stm->fd, 0, 0);
                if (stm->fsize == ADXSTM_FSIZE_UNKNOWN) {
                    stm->fsize = nbyte;
                } else {
                    if (nsct < stm->fofst) {
                        stm->fofst = nsct;
                    }
                    if (nsct < stm->fsize / ADXSTM_SCT_LEN + stm->fofst) {
                        stm->fsize = (nsct - stm->fofst) << 11;
                    }
                }
                ADXSTM_Seek(stm, 0);
                stm->open_req = 0;
            }
        } else {
            SVM_Unlock();
        }
        if (stm->start_req == 1) {
            stm->start_req = 0;
        }
    }
    if (stm->stat == ADXSTM_STAT_READ && stm->opened == 1) {
        adxstmf_stat_exec(stm);
    }
}
