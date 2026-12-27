// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_scan4.c */
/* CRI Sofdec player, creation: taking the frame buffers, and reading a movie's header.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

typedef struct MwsfdFrmBufs {
    void *frm;  /* the reference frames: width * height * 9 / 2 + 10304 bytes */
    void *dec;  /* the decoder's fixed work */
} MwsfdFrmBufs;

int mwsfcre_ConvBufFmtFromMwsfd(int format);
void *MWSFD_Malloc(MwsfdPly *ply, int size);
int mwsfcre_DecideFtypeByHdrInf(SfdAnaInf *inf);
int mwsfdcre_IsPlayableByHdrInf(MwsfdHdrInf *hdr);

char E204161_mwPlyGetHdrInf_NULL_pointer[40] = "E204161: mwPlyGetHdrInf(): NULL pointer";

char E204162_mwPlyGetHdrInf_bufsize_error[48] = "E204162: mwPlyGetHdrInf(): bufsize error";

/* Takes the decoder's reference frames and its fixed work; -1 when there is no memory. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_MallocRfb
int mwsfcre_MallocRfb(MwsfdPly *ply, MwsfdCreInf *cprm, MwsfdFrmBufs *bufs) {
    int ret = 0;
    int size[2];
    int n;

    size[1] = 0x840D0;
    n = cprm->maxWidth * cprm->maxHeight;
    size[0] = n * 9 / 2 + 10304;
    bufs->frm = MWSFD_Malloc(ply, size[0]);
    bufs->dec = MWSFD_Malloc(ply, size[1]);
    if (bufs->frm == 0 || bufs->dec == 0) {
        ret = -1;
    }
    return ret;
}

/* Takes the buffers of the frames waiting to be shown, nfrmPoolWk of them; -1 when there is no memory. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_MallocTab
int mwsfcre_MallocTab(MwsfdPly *ply, MwsfdCreInf *cprm, void **frm) {
    int ret = 0;
    int width = cprm->maxWidth;
    int height = cprm->maxHeight;
    int mbWidth;
    int mbHeight;
    int fmt;
    int nfrm;
    int size;
    int i;

    nfrm = cprm->nfrmPoolWk;
    fmt = mwsfcre_ConvBufFmtFromMwsfd(cprm->bufFmt);
    mbWidth = width / 16;
    mbHeight = height / 16;
    size = (fmt == 2 ? mbWidth * mbHeight * 1024 : mbWidth * mbHeight * 384) + 64;
    for (i = 0; i < nfrm; i++) {
        frm[i] = MWSFD_Malloc(ply, size);
        if (frm[i] == 0) {
            ret = -1;
        }
    }
    return ret;
}

void MWSFFRM_AnalyTotalFrmNum(char *buf, int size, MwsfdHdrInf *hdr);

/* Reads type, picture size, frame rate, sound and number of frames from the start of a movie; valid is 0 when the
   player cannot play it. */
// src: DW4 src/cri/mwsfcre.c mwPlyGetHdrInf
void mwPlyGetHdrInf(char *buf, int size, MwsfdHdrInf *out) {
    MwsfdHdrInf hdr;
    SfdAnaInf inf;

    if (buf == 0 || out == 0) {
        MWSFSVM_Error(E204161_mwPlyGetHdrInf_NULL_pointer);
        return;
    }
    if (size <= 0) {
        MWSFSVM_Error(E204162_mwPlyGetHdrInf_bufsize_error);
        return;
    }
    memset(&hdr, 0, sizeof(hdr));
    SFD_AnalyCreInf(buf, size, &inf);
    if (inf.found == 0 || inf.isAv == 0) {
        *out = hdr;
        out->valid = 0;
        return;
    }
    hdr.type = mwsfcre_DecideFtypeByHdrInf(&inf);
    hdr.width = inf.width;
    hdr.height = inf.height;
    hdr.rate = inf.frameRate;
    hdr.audioFreq = inf.sfreq;
    hdr.audioNch = inf.nch;
    MWSFFRM_AnalyTotalFrmNum(buf, size, &hdr);
    hdr.valid = mwsfdcre_IsPlayableByHdrInf(&hdr);
    *out = hdr;
}

/* Whether the player can play a stream with this header: a known type, a picture no larger than 720x576 and,
   for type 1, an audio rate it supports. */
// src: DW4 src/cri/mwsfcre.c mwsfdcre_IsPlayableByHdrInf
int mwsfdcre_IsPlayableByHdrInf(MwsfdHdrInf *hdr) {
    if (hdr->type == 0) {
        return 0;
    }
    if (hdr->width * hdr->height > 720 * 576) {
        return 0;
    }
    if (hdr->type == 2) {
        return 0;
    }
    if (hdr->type == 1) {
        switch (hdr->audioFreq) {
        case 0:
        case 6000:
        case 12000:
        case 24000:
        case 48000:
            break;
        default:
            return 0;
        }
    }
    return 1;
}
