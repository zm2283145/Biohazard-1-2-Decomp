// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxstm_scan3.c */
#define adxstmf_stat_exec service_CRI_file_stream_read_completion_and_reserve_next_sector_chunk_candidate
/* BOTH GAMES | libraries > cri > adx > adxstm_scan3.c */
/* CRI ADX file streams (ADXSTM): taking a handle on an open file, and the server step of a stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c. */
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
void adxstm_sj_internal_error(void);
extern int adxstm_max_retry;

char D_0021CA90[48] = "E02110501 adxstmf_stat_exec: can't open ";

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

/* The read step of a stream being played: when the read in flight has finished, hands its sectors to the SJ (and
   ends the stream at its last sector or its sector limit); on a read error, gives the chunk back and counts a retry;
   with no read in flight, asks cvFs for as many sectors as the SJ has room for. */
// src: DW4 src/cri/adxstm.c adxstmf_stat_exec
void adxstmf_stat_exec(AdxStmObj *stm) {
    SfdSj *sj;
    int fsstat;
    int nbyte;
    int nsct;
    int fsctsz;
    SfdSjChunk ckrd;
    SfdSjChunk ck;

    sj = stm->sj;
    fsstat = cvFsGetStat(stm->fd);
    SVM_Lock();
    if (stm->rdflg == 1) {
        if (fsstat == 1) {
            stm->rdflg = 0;
            SVM_Unlock();
            nbyte = stm->rdsct << 11;
            SJ_SplitChunk(&stm->rdck, nbyte, &ckrd, &ck);
            sj->vtbl->putChunk(sj, 1, &ckrd);
            sj->vtbl->ungetChunk(sj, 0, &ck);
            stm->curpos += stm->rdsct;
            stm->rdbyte += nbyte;
            stm->rdck.data = 0;
            stm->rdck.len = 0;
            fsctsz = stm->fsize / ADXSTM_SCT_LEN + (stm->fsize % ADXSTM_SCT_LEN > 0);
            if (stm->curpos == stm->eos && stm->eosfunc != 0) {
                stm->eosfunc(stm->eosobj);
            }
            if (stm->curpos >= fsctsz
                || ((unsigned int)stm->rdbyte / ADXSTM_SCT_LEN >= (unsigned int)stm->maxsct
                    && (unsigned int)stm->maxsct < ADXSTM_NO_MAXSCT)) {
                stm->stat = ADXSTM_STAT_READEND;
            }
            stm->rtrycnt = 0;
            return;
        }
        if (fsstat == 3) {
            stm->rdflg = 0;
            SVM_Unlock();
            sj->vtbl->ungetChunk(sj, 0, &stm->rdck);
            stm->rdck.data = 0;
            stm->rdck.len = 0;
            goto retry;
        }
        SVM_Unlock();
        return;
    }
    stm->rdflg = 1;
    stm->rdck.data = 0;
    stm->rdck.len = 0;
    SVM_Unlock();
    if (stm->pause == 1 || stm->stop_req == 1) {
        stm->rdflg = 0;
        return;
    }
    if (stm->fsize == 0) {
        stm->rdsct = 0;
        stm->stat = ADXSTM_STAT_READEND;
        stm->rdflg = 0;
        return;
    }
    if (sj == 0 || sj->vtbl == 0) {
        stm->rdflg = 0;
        adxstm_sj_internal_error();
        return;
    }
    if (stm->buflen - sj->vtbl->getNumData(sj, 0) >= stm->minrdsz) {
        stm->rdflg = 0;
        return;
    }
    sj->vtbl->getChunk(sj, 0, stm->maxrdsz, &ck);
    nsct = ck.len / ADXSTM_SCT_LEN;
    nsct = (nsct < stm->eos - stm->curpos) ? nsct : stm->eos - stm->curpos;
    nsct = (nsct < stm->fsize / ADXSTM_SCT_LEN - stm->curpos) ? nsct : stm->fsize / ADXSTM_SCT_LEN - stm->curpos;
    nsct = (nsct < stm->reqrdsct) ? nsct : stm->reqrdsct;
    cvFsSeek(stm->fd, stm->fofst + stm->curpos, 0);
    stm->rdsct = cvFsReqRd(stm->fd, nsct, ck.data);
    stm->rdck.data = ck.data;
    stm->rdck.len = ck.len;
    if (stm->rdsct > 0) {
        return;
    }
    sj->vtbl->ungetChunk(sj, 0, &stm->rdck);
    stm->rdck.data = 0;
    stm->rdck.len = 0;
    stm->rdflg = 0;
    if (cvFsGetStat(stm->fd) != 3) {
        return;
    }
retry:
    if (adxstm_max_retry >= 0) {
        if (stm->rtrycnt >= adxstm_max_retry) {
            stm->stat = ADXSTM_STAT_ERROR;
        } else {
            stm->rtrycnt++;
        }
    }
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
