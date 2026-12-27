// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sfmps_scan5.c */
/* CRI Sofdec stream splitter: the main loop, one unit (headers and a packet) at a time.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c. */
#define MPS_GetPesInf MPS_GetPketHd
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */
#include "cri/mcp.h"

enum {
    SFD_STAT_PREP = 2
};

int sfmps_RingGetRead(SfdPly *hn, unsigned char **addr, int *len, int limit, int *avail);
int sfmps_DecodeOneUnit(SfdPly *hn, unsigned char *addr, int len, int *used, int total);
int sfmps_RingAddRead(SfdPly *hn, int len);
int sfmps_GetTermDst(SfdPly *hn);
void sfmps_ProcPrep(SfdPly *hn);
void sfmps_ChkPrepFlg(SfdPly *hn);
void sfmps_AdjustAvPlay(SfdPly *hn);
void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video);
void sfmps_SetMvInf(SfdPly *hn);
void sfmps_UpdateOther(SfdPly *hn);
int sfmps_PutAndNotify(SfdSj *sj, int (*cb)(void *obj, int arg), void *obj, int arg, unsigned char *data, int len);
int sfmps_ChkSupply(SfdPly *hn, unsigned char *addr, int len, int total);
void sfmps_SetMpsRaw(SfdPly *hn, MpsHn *mps, unsigned char *data, int len);
void sfmps_SkipNext(SfdPly *hn, unsigned char *buf, int size, int *skip);
void Sofdec_increment_program_context_word14_candidate(void *hn);

int sfmps_CopyAudio();
int sfmps_CopyPadding();
int sfmps_CopyPrvate();
int sfmps_CopyVideo();

int (* const sfmps_CopyPketFn[4])(SfdPly *hn, int stm, unsigned char *data, int len, int pts) = {
    (int (*const)(SfdPly *hn, int stm, unsigned char *data, int len, int pts))sfmps_CopyAudio,
    (int (*const)(SfdPly *hn, int stm, unsigned char *data, int len, int pts))sfmps_CopyVideo,
    (int (*const)(SfdPly *hn, int stm, unsigned char *data, int len, int pts))sfmps_CopyPrvate,
    (int (*const)(SfdPly *hn, int stm, unsigned char *data, int len, int pts))sfmps_CopyPadding,
};

/* Takes the stream apart a unit at a time until the input runs dry or a unit fails. */
// src: DW4 src/cri/sfmps.c sfmps_Demux
int sfmps_DecodeSomeUnit(SfdPly *hn) {
    int ret = 0;
    int total = 0;
    int limit = hn->cre.unit;
    unsigned char *addr;
    int len;
    int avail;
    int used;

    while (total < 0x7FFFFFFF) {
        ret = sfmps_RingGetRead(hn, &addr, &len, limit, &avail);
        if (ret != 0) {
            break;
        }
        ret = sfmps_DecodeOneUnit(hn, addr, len, &used, avail);
        if (ret != 0 || used == 0) {
            break;
        }
        ret = sfmps_RingAddRead(hn, used);
        if (ret != 0) {
            break;
        }
        total += used;
    }
    return ret;
}

/* One server call of the splitter: nothing once its output has ended. While the handle gets ready, its ready flags
   and the movie's information are brought up to date too. */
// src: DW4 src/cri/sfmps.c sfmps_ExecServerSub
int sfmps_ExecServerSub(SfdPly *hn) {
    int ret;

    if (sfmps_GetTermDst(hn) == 1) {
        return 0;
    }
    ret = sfmps_DecodeSomeUnit(hn);
    if (hn->stat == SFD_STAT_PREP) {
        sfmps_ProcPrep(hn);
    }
    return ret;
}

/* Moves the read position of the splitter's input buffer len bytes on. */
// src: DW4 src/cri/sfmps.c sfmps_RingAddRead
int sfmps_RingAddRead(SfdPly *hn, int len) {
    int ret = SFBUF_RingAddRead(hn, hn->trn[1].bufIn, len);

    if (ret != 0) {
        return ret;
    }
    return 0;
}

/* While the handle gets ready: brings the stream counts, the ready flags, the movie's information and the seek record
   up to date. */
// src: DW4 src/cri/sfmps.c sfmps_ProcPrep
void sfmps_ProcPrep(SfdPly *hn) {
    int audio;
    int video;

    sfmps_GetStmNum(hn, &audio, &video);
    sfmps_ChkPrepFlg(hn);
    sfmps_SetMvInf(hn);
    sfmps_AdjustAvPlay(hn);
    sfmps_UpdateOther(hn);
}

/* Outbreak's SFPTS_WritePtsQue takes no `full` out-parameter; the header's prototype has one. */
int SFPTS_WritePtsQueNoFull(void *sfd, int index, SfdItem *item) __asm__("SFPTS_WritePtsQue");

/* Copies len bytes of elementary stream into the output ring buffer of channel ch (in two pieces when it wraps),
   queueing the time stamp when there is one. Zero when the ring has no room. */
// src: DW4 src/cri/sfmps.c sfmps_PutEs
int sfmps_CopyDstBuft(SfdPly *hn, int ch, unsigned char *data, int len, int pts) {
    SfdBufStat area;
    SfdItem e;
    int ret;
    char *addr0;
    char *addr1;
    int len0;
    int tail;

    ret = SFBUF_RingGetWrite(hn, ch, &area);
    if (ret != 0) {
        return ret;
    }
    len0 = area.ck0.len;
    addr0 = area.ck0.data;
    addr1 = area.ck1.data;
    tail = area.tailLen;
    if (len0 + area.ck1.len < len) {
        return 0;
    }
    if (len0 >= len) {
        MEM_Copy(addr0, (char *)data, len);
    } else {
        MEM_Copy(addr0, (char *)data, len0);
        MEM_Copy(addr1, (char *)data + len0, len - len0);
    }
    ret = SFBUF_RingAddWrite(hn, ch, len, tail);
    if (ret != 0) {
        return ret;
    }
    if (pts >= 0) {
        e.pos = pts;
        e.addr = addr0;
        e.size = len;
        ret = SFPTS_WritePtsQueNoFull(hn, ch, &e);
        if (ret != 0) {
            return ret;
        }
    }
    return 1;
}

extern int (*const sfmps_CopyPketFn[4])(SfdPly *hn, int stm, unsigned char *data, int len, int pts);

/* Hands the packet data at `data` to the stream object registered for its id or, failing that, to the copy
   function of its kind. *used is the size taken (set only when it all went in) and *result the handler's answer. */
// src: DW4 src/cri/sfmps.c sfmps_PutPes
int sfmps_CopyPketData(SfdPly *hn, unsigned char *data, int len, int *used, int *result) {
    SfdMpsPrm *prm;
    MpsPesInf pes;
    int ret = 0;
    int size;
    int id;
    int kind;
    int no;
    int pts;
    SfdSj *obj;

    *used = 0;
    *result = 0;
    prm = hn->trn[1].hn.mps;
    if (MPS_GetPesInf(prm->mps, &pes) != 0) {
        ret = sfd_ReportError(hn, 0xFF000D06);
    }
    size = pes.dataSize;
    id = pes.streamId;
    kind = pes.streamKind;
    no = pes.streamNo;
    pts = pes.pts;
    if (size < 0) {
        return sfd_ReportError(hn, 0xFF000D0E);
    }
    if (size == 0) {
        *used = 0;
        *result = 1;
        return 0;
    }
    if (len < size) {
        return 0;
    }
    obj = prm->object[id - 0xBC];
    if (obj != 0) {
        *result = sfmps_PutAndNotify(obj, prm->stmCb, prm->stmCbObj, id, data, size);
    } else {
        *result = sfmps_CopyPketFn[kind](hn, no, data, size, pts);
    }
    if (*result != 0) {
        if (*result == 1) {
            *used = size;
        } else {
            ret = *result;
        }
    }
    return ret;
}

/* Decodes the unit at addr: the headers by MPS_DecodeChunk, then by what they were: an end code, padding to skip,
   or a packet to copy. *used is the number of bytes to take off the input. */
// src: DW4 src/cri/sfmps.c sfmps_DemuxChunk
int sfmps_DecodeOneUnit(SfdPly *hn, unsigned char *addr, int len, int *used, int total) {
    SfdMpsPrm *prm;
    MpsHn *mps;
    int ret;
    int hdrLen;
    int flags;
    int skip;
    int copied;
    int result;

    ret = 0;
    *used = 0;
    prm = hn->trn[1].hn.mps;
    mps = prm->mps;
    if (sfmps_ChkSupply(hn, addr, len, total) == 0) {
        return ret;
    }
    if (MPS_DecodeChunk(mps, addr, len, &hdrLen, &flags) != 0) {
        ret = sfd_ReportError(hn, 0xFF000D03);
    }
    if (flags & MPS_SC_SYSHDR) {
        sfmps_SetMpsRaw(hn, mps, addr, len);
    }
    if (flags == MPS_SC_END && SFCON_IsEndcodeSkip(hn) != 0) {
        Sofdec_increment_program_context_word14_candidate(hn);
        *used = 4;
    } else if (flags == MPS_SC_END && SFCON_IsSystemEndcodeSkip(hn) != 0) {
        *used = 4;
    } else if (flags == 0) {
        sfmps_SkipNext(hn, addr, len, &skip);
        *used = skip;
    } else if (!(flags & MPS_SC_PES)) {
        ret = sfd_ReportError(hn, 0xFF000D05);
    } else {
        ret = sfmps_CopyPketData(hn, addr + hdrLen, len - hdrLen, &copied, &result);
        if (result == 1) {
            *used = hdrLen + copied;
        }
    }
    return ret;
}
