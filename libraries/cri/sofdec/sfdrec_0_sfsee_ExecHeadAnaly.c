// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_sfsee_ExecHeadAnaly.c */
/* CRI Sofdec seeking (SFSEE): ending the analysis.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

int sfsee_IsAudioAnalyzing(SfdPly *hn, SfdRecAudio *rate, int *status);
int sfsee_IsVideoAnalyzing(SfdPly *hn, SfdRecVideo *rate, int *status);
int sfsee_IsMpsStream(SfdPly *hn);
int sfsee_UpdateEByteRate(SfdPly *hn);

/* Ends the analysis once the audio's and the video's rates are there, and settles the movie's byte rate. */
// src: DW4 src/cri/sfdrec.c sfsee_ExecHeadAnaly
void sfsee_ExecHeadAnaly(SfdPly *hn) {
    SfdRec *record = hn->see.rec;
    SfdHdrInf *hdr = &record->hdrInf;
    SfdRecSys *sys = &record->sys;
    SfdRecVideo *video = &record->video;
    SfdRecAudio *audio = &record->audio;
    int audioStatus;
    int videoStatus;
    int time;
    int unit;

    if (record->state != 0) {
        return;
    }
    if (sfsee_IsAudioAnalyzing(hn, audio, &audioStatus) != 0) {
        return;
    }
    if (sfsee_IsVideoAnalyzing(hn, video, &videoStatus) != 0) {
        return;
    }
    if (sfsee_IsMpsStream(hn) != 0) {
        sys->valid = 1;
        if (hdr->valid == 0) {
            time = sys->time;
        } else if (hdr->muxRate > 0) {
            int count = hdr->muxRate;
            int rate = record->fsize;
            int base = hdr->mux.totalTime;
            if (rate > 0 && base > 0) {
                time = UTY_MulDiv(rate, 1000, base);
            } else {
                time = count;
            }
        } else if (SFHDS_GetMuxVerNum(hn) < 108) {
            time = (sys->time << 11) / 2018;
        } else {
            time = sys->time;
        }
        unit = sys->unit;
    } else if (videoStatus != 0) {
        time = video->time;
        unit = video->unit;
    } else if (audioStatus != 0) {
        time = audio->time;
        unit = audio->unit;
    } else {
        return;
    }
    record->time = time;
    record->unit = unit;
    record->state = 1;
    sfsee_UpdateEByteRate(hn);
}
