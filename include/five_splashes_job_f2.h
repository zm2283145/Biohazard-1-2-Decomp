#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > five_splashes_job_f2.h */
#ifndef FIVE_SPLASHES_JOB_F2_H
#define FIVE_SPLASHES_JOB_F2_H

#include "common.h"
#include "room_model_and_choice_jobs_f2.h"

/* The job, as far as its five spots. */
typedef struct {
    u8 unk0[0x60];
    s32 spot[5];
} SplashSpotsJob;

extern s16 D_24A398[4];
extern f32 D_0074E020[][3];
extern f32 D_0074E050[];
extern s32 D_0074E060[];

void Effect_SpawnWithFloorMark(f32 *pos, s32 turn, f32 size, s32 sound);
void *Effect_SpawnWithCounter(s32 id, void *m, f32 *ofs, s32 counter);

void Job_MakeFiveSplashes(SplashSpotsJob *job);

#endif
#endif
