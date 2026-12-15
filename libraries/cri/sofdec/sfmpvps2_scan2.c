// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpvps2_scan2.c */
/* CRI Sofdec video on the PlayStation 2 (SFMPVP): the callbacks of Sony's decoder, its kept state and the count of
   pictures.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpvps2.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mpv_ob.h" /* Outbreak's layout */
#include "sdk/libmpeg.h"
#include "cri/mps_ob.h" /* Outbreak's layout */

extern sceMpeg sfmpvp_bkup_buf;
extern int sfmpvp_mpeg_errflg;
extern char sfmpvp_mpeg_errdata[8];
int viBufStopDMA(SfdIpuStream *stream);
int viBufRestartDMA(SfdIpuStream *stream);

/* Sony's decoder reports an error: keeps it for the library and for the handle. */
// src: DW4 src/cri/sfmpvps2.c mpegError
int mpegError(sceMpeg *mp, sceMpegCbDataError *cbdata, SfdPly *player) {
    SfdMpv *mpv;
    sfmpvp_mpeg_errflg = 1;
    __builtin_memcpy(sfmpvp_mpeg_errdata, cbdata, 8);
    mpv = player->trn[2].hn.mpv;
    __builtin_memcpy(&mpv->ipu.error, cbdata, 8);
    sfd_ReportError(player, 0xFF000F40);
    return 1;
}

/* Sony's decoder asks for its input to stop. */
// src: DW4 src/cri/sfmpvps2.c mpegStopDMA
int mpegStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    viBufStopDMA(&mpv->ipu.stream);
    return 1;
}

/* Sony's decoder asks for its input to go on. */
// src: DW4 src/cri/sfmpvps2.c mpegRestartDMA
int mpegRestartDMA(int unused0, int unused1, SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    viBufRestartDMA(&mpv->ipu.stream);
    return 1;
}

/* Keeps the state of Sony's decoder while a handle is reset. */
// src: DW4 src/cri/sfmpvps2.c sfmpvp_SaveMpvp
void sfmpvp_SaveMpvp(SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    UTY_MemcpyByte(&sfmpvp_bkup_buf, &mpv->ipu.mpeg, 0x48);
}

/* Takes the kept state of Sony's decoder back. */
// src: DW4 src/cri/sfmpvps2.c sfmpvp_RestoreMpvp
void sfmpvp_RestoreMpvp(SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    UTY_MemcpyByte(&mpv->ipu.mpeg, &sfmpvp_bkup_buf, 0x48);
}

/* Counts the picture start codes in newly supplied video data, including one split across the end of the
   last supply. */
// src: DW4 src/cri/sfmpvps2.c SFMPVP_SearchPsc
void SFMPVP_SearchPsc(void *sfd, unsigned char *data, int size) {
    SfdPly *player = sfd;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdIpuCtl *ipu = &mpv->ipu;
    unsigned char win[6];
    unsigned char *hit;
    int i = 0;
    int skip;
    ipu->pscCount += ipu->pscNext;
    ipu->pscNext = ipu->pscFound;
    ipu->pscFound = 0;
    win[0] = ipu->tail0;
    win[1] = ipu->tail1;
    win[2] = ipu->tail2;
    win[3] = data[0];
    win[4] = data[1];
    win[5] = data[2];
    while (i < (size < 4 ? size : 3)) {
        if (win[i] == 0 && win[i + 1] == 0 && win[i + 2] == 1 && win[i + 3] == 0) {
            ipu->pscFound++;
            break;
        }
        i++;
    }
    if (size < 3) {
        ipu->tail0 = win[size];
        ipu->tail1 = win[size + 1];
        ipu->tail2 = win[size + 2];
    } else {
        ipu->tail0 = data[size - 3];
        ipu->tail1 = data[size - 2];
        ipu->tail2 = data[size - 1];
    }
    while (size >= 4) {
        hit = MPV_SearchDelim(data, size, 4);
        if (hit == 0) {
            break;
        }
        ipu->pscFound++;
        hit += 4;
        skip = hit - data;
        data = hit;
        size -= skip;
    }
}
