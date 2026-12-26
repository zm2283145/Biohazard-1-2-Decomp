/* FILE 2 ONLY | include > actor_start_motion_track_f2.h */
#ifndef ACTOR_START_MOTION_TRACK_F2_H
#define ACTOR_START_MOTION_TRACK_F2_H

#include "common.h"
#include "object.h"

/* A character, as far as its two sets of motion tracks. */
typedef struct {
    u8 unk0[0x1E4];
    MotionTrack main[12];
    MotionTrack other[12];
} TrackRows;

/* A set of motions: how many layers, and the motions' numbers. */
typedef struct {
    u8 first;           /* 0x00 */
    u8 count;           /* 0x01 */
    u8 kind;            /* 0x02 */
    u8 unk3;
    u16 id[2000];       /* 0x04 */
    u16 at[1];          /* 0xFA4 */
} MotionIdSet;

/* A motion set from one of its motions on, as far as the second list. */
typedef struct {
    u16 unk0[2000];
    u16 at;
} MotionIdSetTail;

f32 flGetMotionSetTime();
s8 flGetMotionSetLoopInfo(s32 m, f32 *restart);
/* match: flSetMotionEx and find_and_clear_animation_track_links have no prototype here, as their caller saw them */
s32 Anim_PoseLayer(f32 frame, FlBone *root, s32 id); /* match: the frame is worked out first */

void Actor_StartTrackOfBank(f32 start, DrawObjFull *o, void *motions, s32 id, s32 track, s32 bank);

#endif
