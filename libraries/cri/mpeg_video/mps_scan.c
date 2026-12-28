// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > mpeg video > mps_scan.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define mpsdmx_Finish MPSGET_Finish
#include "cri/mps_ob.h" /* Outbreak's layout */
#include "cri/mps.h"
#include "cri/mpsbits.h"

extern MpsWork *mps_work[];

/* matching construct: hand search — returns the validation result on the success path (keeps it live in v0,
   so the copy uses v1/a0); the error path returns no value, as in the implicit-int original */
// src: DW4 src/cri/mps.c MPS_GetPackHd
int MPS_GetPackHd(MpsHn *mps, MpsPackHd *out)  {
    int result;

    result = MPSLIB_CheckHn(mps);
    if (result != 0) {
        MPSLIB_SetErr(0, 0xFF020201);
        return;
    }
    *out = mps->pack;
    return result;
}

int MPS_Destroy(MpsHn *mps);

// src: DW4 src/cri/mps.c MPS_Finish
void MPS_Finish(void)  {
    MpsWork *work = mps_work[0];
    MpsHn *hn = work->hn;
    int nhn = work->nhn;
    int i;

    for (i = 0; i < nhn; i++) {
        MpsHn *mps = &hn[i];
        if (mps->stat != MPS_HN_FREE)
            MPS_Destroy(mps);
    }
    mpsutl_Finish();
    mpsdmx_Finish();
}

int MPSLIB_SetErr(MpsHn *mps, int code);

int MPSLIB_CheckHn(MpsHn *mps);

MpsHn *mpslib_SearchFreeHn(void);

// src: DW4 src/cri/mps.c mpslib_SearchFreeHn
MpsHn *mpslib_SearchFreeHn(void)  {
    int nhn = mps_work[0]->nhn;
    MpsHn *hn = mps_work[0]->hn;
    int i;

    for (i = 0; i < nhn; i++) {
        if (hn[i].stat == MPS_HN_FREE) {
            return &hn[i];
        }
    }
    return 0;
}

int MPS_Destroy(MpsHn *mps);

void mpslib_InitPack(int *pack) {
    pack[0] = -1;
    pack[1] = -1;
    pack[2] = -1;
}

void UTY_MemsetDword(void *dst, int value, unsigned int count);
void MPSLIB_InitErrInf(void *inf);
void mpslib_InitSys(void *sys);
void mpslib_InitPket(void *pket);

int *mpslib_InitHn(int *hn) {
    UTY_MemsetDword(hn, 0, 0x30);
    hn[0] = 2;
    MPSLIB_InitErrInf(hn + 1);
    hn[4] = 2;
    mpslib_InitPack(hn + 5);
    mpslib_InitSys(hn + 8);
    mpslib_InitSys(hn + 16);
    mpslib_InitSys(hn + 24);
    mpslib_InitSys(hn + 32);
    mpslib_InitPket(hn + 40);
    return hn;
}

int MPSDEL_CheckDelim(unsigned char *p);
void mpsdec_DecPackHd(MpsPackHd *out, unsigned char *p, int *len);
void mpsdec_DecSysHd(MpsSysHd *out, unsigned char *p, int *len);
void mpsdec_DecPketHd(MpsPesInf *out, unsigned char *p, int *len, int mode);

/* Decodes the header at p by its start code kind (left in *kind, the bytes taken in *len); 1 for a pack or
   system header, 0 for a packet or no header. */
int mpsdec_DecOneHd(MpsHn *mps, unsigned char *p, int unused, int *len, int *kind) {
    int ret;
    unsigned int k;

    *len = 0;
    k = MPSDEL_CheckDelim(p);
    *kind = k;
    ret = 0;
    switch (k) {
    case MPS_SC_PACK:
        ret = 1;
        mpsdec_DecPackHd(&mps->pack, p, len);
        break;
    case MPS_SC_SYSHDR:
        ret = 1;
        mpsdec_DecSysHd(&mps->sysHd, p, len);
        break;
    case MPS_SC_PES:
        mpsdec_DecPketHd(&mps->pes, p, len, mps->pesSw);
        break;
    }
    return ret;
}

/* Reads a pack header: the stream is MPEG-1 when its first two bits are 0; the 33-bit clock reference is kept as bits
   32 to 2 in the second word. */
// src: DW4 src/cri/mpsdmx.c mpsdmx_ParsePack
void mpsdec_DecPackHd(MpsPackHd *out, unsigned char *p, int *len) {
    unsigned int cur, nxt;
    int bit;
    char *rp;
    unsigned int prefix, scrHi, scrMid, scrLo, muxRate;

    BITS_INIT(p + 4, cur, nxt, bit, rp);
    BITS_GET2(prefix, cur, nxt, bit, rp);
    BITS_SKIP(2, cur, nxt, bit, rp);
    BITS_GET(scrHi, 3, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(scrMid, 15, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(scrLo, 15, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(muxRate, 22, cur, nxt, bit, rp);
    out->scr[0] = prefix == 0;
    out->scr[1] = (scrHi << 28) | (scrMid << 13) | (scrLo >> 2);
    out->muxRate = muxRate;
    *len = 12;
}

/* Reads a system header: its bounds and flags; the per-stream entries are skipped. */
// src: DW4 src/cri/mpsdmx.c mpsdmx_ParseSysHd
void mpsdec_DecSysHd(MpsSysHd *out, unsigned char *p, int *len) {
    unsigned int cur, nxt;
    int bit;
    char *rp;
    unsigned char *end;
    unsigned char *next;

    BITS_INIT(p + 4, cur, nxt, bit, rp);
    BITS_GET(out->headerLength, 16, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(out->rateBound, 22, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(out->audioBound, 6, cur, nxt, bit, rp);
    BITS_GET1(out->fixedFlag, cur, nxt, bit, rp);
    BITS_GET1(out->cspsFlag, cur, nxt, bit, rp);
    BITS_GET1(out->audioLockFlag, cur, nxt, bit, rp);
    BITS_GET1(out->videoLockFlag, cur, nxt, bit, rp);
    BITS_SKIP(1, cur, nxt, bit, rp);
    BITS_GET(out->videoBound, 5, cur, nxt, bit, rp);
    BITS_SKIP(8, cur, nxt, bit, rp);
    /* match: the loop test is the sign bit read as a shift; (int)cur < 0 leaves a nop in the likely-branch slot */
    while (cur >> 31) {
        BITS_SKIP(24, cur, nxt, bit, rp);
    }
    end = (unsigned char *)rp + ((bit + 7) >> 3);
    next = end - 8;
    *len = next - p;
    if (MPSDEL_CheckDelim(next) == 0 && MPSDEL_CheckDelim(end - 7) == MPS_SC_PES) {
        *len += 1;
    }
}

/* Reads a PES packet header: stream id and kind, length, P-STD buffer size and the time stamps. mode 2 reads a 16-bit
   length, any other value a 32-bit one. */
// src: DW4 src/cri/mpsdmx.c mpsdmx_ParsePes
void mpsdec_DecPketHd(MpsPesInf *pes, unsigned char *pos, int *len, int pesSw) {
    unsigned int cur, nxt;
    int bit;
    char *rp;
    unsigned int streamId, bufferBoundScale, bufferSizeBound, tsHi, tsMid, tsLo, peek;
    int streamKind, streamNo;
    int headerBase;
    unsigned char *end;

    BITS_INIT(pos + 3, cur, nxt, bit, rp);
    BITS_GET(streamId, 8, cur, nxt, bit, rp);
    pes->streamId = streamId;
    if (streamId - 0xE0 < 16) {
        streamKind = MPS_PES_VIDEO;
        streamNo = streamId - 0xE0;
    } else if (streamId - 0xC0 < 32) {
        streamKind = MPS_PES_AUDIO;
        streamNo = streamId - 0xC0;
    } else if (streamId == 0xBD) {
        streamKind = MPS_PES_PRIVATE;
        streamNo = 1;
    } else if (streamId == 0xBF) {
        streamKind = MPS_PES_PRIVATE;
        streamNo = 2;
    } else if (streamId == 0xBE) {
        streamKind = MPS_PES_PADDING;
        streamNo = 0;
    } else {
        streamKind = MPS_PES_OTHER;
        streamNo = 0;
    }
    pes->streamKind = streamKind;
    pes->streamNo = streamNo;
    if (pesSw == 2) {
        BITS_GET(pes->packetLength, 16, cur, nxt, bit, rp);
        headerBase = 6;
    } else {
        BITS_GET32(pes->packetLength, cur, nxt, bit, rp);
        headerBase = 8;
    }
    if (streamId - 0xBE < 2) {
        *len = headerBase;
        pes->dataSize = pes->packetLength;
        return;
    }
    for (;;) {
        BITS_PEEK(peek, 8, cur, nxt, bit);
        if (peek != 0xFF) {
            break;
        }
        BITS_SKIP(8, cur, nxt, bit, rp);
    }
    BITS_PEEK(peek, 2, cur, nxt, bit);
    if (peek == 1) {
        BITS_SKIP(2, cur, nxt, bit, rp);
        BITS_GET1(bufferBoundScale, cur, nxt, bit, rp);
        BITS_GET(bufferSizeBound, 13, cur, nxt, bit, rp);
        bufferSizeBound <<= 7;
        if (bufferBoundScale != 0) {
            bufferSizeBound <<= 3;
        }
        pes->stdBufferSize = bufferSizeBound;
    }
    BITS_PEEK(peek, 4, cur, nxt, bit);
    if (peek == 2) {
        BITS_SKIP(4, cur, nxt, bit, rp);
        BITS_GET(tsHi, 3, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        BITS_GET(tsMid, 15, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        BITS_GET(tsLo, 15, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        pes->pts = (tsHi << 28) | (tsMid << 13) | (tsLo >> 2);
        pes->dts = -1;
    } else if (peek == 3) {
        BITS_SKIP(4, cur, nxt, bit, rp);
        BITS_GET(tsHi, 3, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        BITS_GET(tsMid, 15, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        BITS_GET(tsLo, 15, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        pes->pts = (tsHi << 28) | (tsMid << 13) | (tsLo >> 2);
        BITS_SKIP(4, cur, nxt, bit, rp);
        BITS_GET(tsHi, 3, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        BITS_GET(tsMid, 15, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        BITS_GET(tsLo, 15, cur, nxt, bit, rp);
        BITS_SKIP(1, cur, nxt, bit, rp);
        pes->dts = (tsHi << 28) | (tsMid << 13) | (tsLo >> 2);
    } else {
        BITS_SKIP(8, cur, nxt, bit, rp);
        pes->pts = -1;
        pes->dts = -1;
    }
    end = (unsigned char *)rp + ((bit + 7) >> 3) - 8;
    *len = end - pos;
    pes->dataSize = pes->packetLength + headerBase - *len;
}

int MPS_DecodeChunk(MpsHn *mps, unsigned char *pos, int n, int *len, MpsScKind *flags) {
    int size;
    int kinds;
    int more;
    int kind;
    MpsSysHd *sysHd;

    *len = 0;
    *flags = 0;
    if (MPSLIB_CheckHn(mps) != 0) {
        return MPSLIB_SetErr(0, 0xFF020301);
    }
    while (n >= 4) {
        more = mpsdec_DecOneHd(mps, pos, n, &size, &kinds);
        pos += size;
        n -= size;
        *flags |= kinds;
        *len += size;
        if (more == 0) {
            break;
        }
    }
    if (*flags & MPS_SC_SYSHDR) {
        sysHd = &mps->sysHd;
        kind = 0;
        if (sysHd->audioBound == 0) {
            kind = (sysHd->videoBound != 0) ? 1 : 2;
        }
        mps->sysHdKind[kind] = *sysHd;
    }
    return 0;
}

MpsWork *mps_work[20] = {
    0, 0, (MpsWork *)0x1010000, (MpsWork *)0x2030303, (MpsWork *)0x2040304, (MpsWork *)0x2050305,
    (MpsWork *)0x6070707, (MpsWork *)0xa080b08, (MpsWork *)0x8080908, (MpsWork *)0x6080708, (MpsWork *)0x160a170a,
    (MpsWork *)0x140a150a, (MpsWork *)0x120a130a, (MpsWork *)0x220b230b, (MpsWork *)0x200b210b, (MpsWork *)0x1e0b1f0b,
    (MpsWork *)0x1c0b1d0b, (MpsWork *)0x1a0b1b0b, (MpsWork *)0x180b190b, (MpsWork *)0x80b0f0b,
};
