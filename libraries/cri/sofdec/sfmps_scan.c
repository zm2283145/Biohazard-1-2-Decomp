// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmps_scan.c */
/* CRI Sofdec stream splitter: its buffers' flags, the system headers it has seen and the user data output.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */
#include "cri/mcp.h"

/* Outbreak's symbols for DW4's two system-header getters: its MPS_GetSysHd is DW4's MPS_GetSysHdOfKind, and its
   MPS_GetLastSysHd is DW4's MPS_GetSysHd */
int MPS_GetSysHdOfKind(MpsHn *mps, MpsSysHd *out, int kind) __asm__("MPS_GetSysHd");
int MPS_GetSysHd(MpsHn *mps, MpsSysHd *out) __asm__("MPS_GetLastSysHd");

enum {
    SFMPS_OUT_VIDEO = 0,
    SFMPS_OUT_AUDIO = 1,
    SFMPS_OUT_USER = 2,
    SFMPS_NO_CH = 8
};

SfdBufInf *sfmps_GetSupSj(SfdPly *hn);
int sfmps_CopySj(SfdSj *sj, unsigned char *data, int len);
int sfmps_GetPrepDst(SfdPly *hn);
void sfmps_SetPrepDst(SfdPly *hn, int value);
int sfmps_IsPrepEnd(SfdPly *hn, int ch);
int sfmps_DestroySub(MpsHn *mps);
SfdRecSys *sfmps_GetHd(SfdPly *hn);

/* The next piece of input: *addr and *len the first part, *total with the part after the ring's wrap. It does not use
   limit. */
// src: DW4 src/cri/sfmps.c sfmps_RingGetRead
int sfmps_RingGetRead(SfdPly *hn, unsigned char **addr, int *len, int limit, int *total) {
    SfdBufStat stat;
    int ret;

    ret = SFBUF_RingGetRead(hn, hn->trn[1].bufIn, &stat);
    if (ret == 0) {
        *len = stat.ck0.len;
        *addr = (unsigned char *)stat.ck0.data;
        *total = stat.ck0.len + stat.ck1.len;
    }
    return ret;
}

/* Hands len bytes of stream id to the user data output, and calls the two callbacks registered for that stream when
   they went in. Without an output for it the data is dropped. */
// src: DW4 src/cri/sfmps.c sfmps_PutUoch
int sfmps_PutUoch(SfdPly *hn, int id, unsigned char *data, int len) {
    SfdUoch uoch;
    int ret;
    void (*begin)(void *hn, int id);
    void (*end)(void *arg, int id);
    void *arg;

    if (hn->trn[1].bufOut[SFMPS_OUT_USER] == SFMPS_NO_CH) {
        return 1;
    }
    SFBUF_GetUoch(hn, hn->trn[1].bufOut[SFMPS_OUT_USER], id, &uoch);
    begin = uoch.begin;
    end = uoch.end;
    arg = uoch.arg;
    if (uoch.sj == 0) {
        return 1;
    }
    ret = sfmps_CopySj(uoch.sj, data, len);
    if (ret == 1) {
        if (begin != 0) {
            begin(hn, id);
        }
        if (end != 0) {
            end(arg, id);
        }
    }
    return ret;
}

/* Whether all three output buffers are marked as ended. */
// src: DW4 src/cri/sfmps.c sfmps_GetTermDst
int sfmps_GetTermDst(SfdPly *hn) {
    SfdTrnSlot *mps = &hn->trn[1];
    int a;
    int b;
    int c;

    a = SFBUF_GetTermFlg(hn, mps->bufOut[1]);
    b = SFBUF_GetTermFlg(hn, mps->bufOut[0]);
    c = SFBUF_GetTermFlg(hn, mps->bufOut[2]);
    return a & b & c;
}

/* Marks the output buffers as ready once enough input has come in. */
// src: DW4 src/cri/sfmps.c sfmps_ChkPrepFlg
void sfmps_ChkPrepFlg(SfdPly *hn) {
    int in;

    if (sfmps_GetPrepDst(hn) != 1) {
        in = hn->trn[1].bufIn;
        if (SFBUF_GetPrepFlg(hn, in) == 1 && sfmps_IsPrepEnd(hn, in) != 0) {
            sfmps_SetPrepDst(hn, 1);
        }
    }
}

/* Whether any of the three output buffers is marked as ready. */
// src: DW4 src/cri/sfmps.c sfmps_GetPrepDst
int sfmps_GetPrepDst(SfdPly *hn) {
    SfdTrnSlot *mps = &hn->trn[1];
    int a;
    int b;
    int c;

    a = SFBUF_GetPrepFlg(hn, mps->bufOut[1]);
    b = SFBUF_GetPrepFlg(hn, mps->bufOut[0]);
    c = SFBUF_GetPrepFlg(hn, mps->bufOut[2]);
    return a | b | c;
}

/* Sets the ready flag of the three output buffers. */
// src: DW4 src/cri/sfmps.c sfmps_SetPrepDst
void sfmps_SetPrepDst(SfdPly *hn, int value) {
    SfdTrnSlot *mps = &hn->trn[1];

    SFBUF_SetPrepFlg(hn, mps->bufOut[1], value);
    SFBUF_SetPrepFlg(hn, mps->bufOut[0], value);
    SFBUF_SetPrepFlg(hn, mps->bufOut[2], value);
}

/* The largest numbers of audio and video streams announced by the three kinds of system header seen so far. */
// src: DW4 src/cri/sfmps.c sfmps_GetStmNum
void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video) {
    MpsSysHd hd;
    int i = 0;
    int maxAudio = 0;
    int maxVideo = 0;
    SfdMpsPrm *prm = hn->trn[1].hn.mps;
    MpsHn *mps = prm->mps;

    do {
        MPS_GetSysHdOfKind(mps, &hd, i++);
        if (hd.audioBound >= maxAudio) {
            maxAudio = hd.audioBound;
        }
        if (hd.videoBound >= maxVideo) {
            maxVideo = hd.videoBound;
        }
    } while (i < 3);
    prm->videoBound = maxVideo;
    prm->audioBound = maxAudio;
    *audio = maxAudio;
    *video = prm->videoBound;
}

/* Keeps a system header as it came (up to 176 bytes) in the seek record: one that announces video in the first place,
   one with audio only in the second. */
// src: DW4 src/cri/sfmps.c sfmps_SetMpsRaw
void sfmps_SetMpsRaw(SfdPly *hn, MpsHn *mps, unsigned char *data, int len) {
    SfdRecSys *rec;
    SfdSysHd *raw;
    char *dst;
    MpsSysHd sys;
    int n;

    rec = sfmps_GetHd(hn);
    if (rec == 0 || rec->valid != 0) {
        return;
    }
    MPS_GetSysHd(mps, &sys);
    n = len > 176 ? 176 : len;
    raw = &rec->syshd;
    if (sys.videoBound > 0) {
        raw->len[0] = n;
        dst = raw->data[0];
    } else if (sys.audioBound > 0) {
        raw->len[1] = n;
        dst = raw->data[1];
    } else {
        return;
    }
    MEM_Copy(dst, (char *)data, n);
}

/* Frees the handle's demultiplexer. */
// src: DW4 src/cri/sfmps.c SFMPS_Destroy
void SFMPS_Destroy(SfdPly *hn) {
    if (sfmps_DestroySub(hn->trn[1].hn.mps->mps) != 0) {
        sfd_ReportError(hn, 0xFF000D0A);
    }
}

/* Decodes the two system headers kept in the seek record again, after a seek. */
// src: DW4 src/cri/sfmps.c sfmps_ReprocessHdr
int sfmps_ReprocessHdr(SfdPly *hn, SfdMpsPrm *prm, SfdRecSys *rec) {
    int consumed;
    int flags;
    SfdSysHd *raw = &rec->syshd;
    MpsHn *mps = prm->mps;
    int r0 = MPS_DecodeChunk(mps, (unsigned char *)raw->data[0], raw->len[0], &consumed, &flags);
    int r1 = MPS_DecodeChunk(mps, (unsigned char *)raw->data[1], raw->len[1], &consumed, &flags);

    if (r0 != 0 || r1 != 0) {
        return sfd_ReportError(hn, 0xFF000D0D);
    }
    return r1;
}

/* Whether the input has received enough to start: the bytes of condition 22, or the whole buffer if that is
   smaller. */
// src: DW4 src/cri/sfmps.c sfmps_IsPrepEnd
int sfmps_IsPrepEnd(SfdPly *hn, int ch) {
    int *cond = hn->cond;
    SfdBufInf *in = sfmps_GetSupSj(hn);
    int size = hn->cre.bufSize[0];
    int need = cond[22];
    int prep;

    if (size <= 0) {
        size = in->size;
    }
    if (size <= 0) {
        size = need;
    }
    prep = (size < need) ? size : need;
    if (SFBUF_GetWTot(hn, 0) >= prep) {
        return 1;
    }
    return 0;
}

/* Counts one more stream joined on (SFMPS_GetConcatCnt reads the count). */
void Sofdec_increment_program_context_word14_candidate(void *sfd) {
    SfdPly *hn = sfd;

    hn->trn[1].hn.mps->nPics++;
}
