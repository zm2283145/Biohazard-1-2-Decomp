#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > pick_music_for_enemy_set_job_f2.h */
#ifndef PICK_MUSIC_FOR_ENEMY_SET_JOB_F2_H
#define PICK_MUSIC_FOR_ENEMY_SET_JOB_F2_H

#include "common.h"
#include "job.h"
#include "options.h"
#include "row_views_f2.h"
#include "world_state.h"

/* A set of enemies, as far as its kind. */
typedef struct {
    u8 unk0[2];
    u8 kind;            /* 0x02 */
    u8 pad3;            /* 0x03 */
    u8 row;             /* 0x04 */
    u8 unk5[0x5B];
} MusicEnemySet;

/* The job, as far as what it plays. */
typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[7];
    s16 wait;           /* 0x0C */
    s16 set;            /* 0x0E */
    s16 last;           /* 0x10 */
} MusicJob;

extern MusicEnemySet gEnemySets[];
extern EnemyRowByte D_0071A052[];
extern EnemyRowByte gEnemySetsReleased[];
extern u32 gEnemyGroupsGone[];
extern u32 D_0048ACD0[];
extern u16 gOptionsRoom[];

s32 request_stream_or_prior_transition();
void configure_stream_channel_level_ramp(s32 n, s32 a, s32 b);
void Job_Clear();

void Job_PickMusicForEnemySet(Job *j);

#endif
#endif
