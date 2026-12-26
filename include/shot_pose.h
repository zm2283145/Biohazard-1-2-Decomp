#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > shot_pose.h */
#ifndef SHOT_POSE_H
#define SHOT_POSE_H

/* Shared types and declarations for shot pose drop effects. */

#include "common.h"
#include "enemy.h"
#include "enemy_hit.h"

typedef struct {
    u8 unk0[8];
    u8 step;
    u8 unk9[9];
    s16 timer3;
    u8 unk14[20];
    Enemy *owner;
    u8 unk2C[12];
    f32 pos[3];
    u8 unk44[12];
    Mat44 mtx;
    u8 unk90[48];
    f32 vel[3];
    f32 acc[3];
    u8 unkD8[61];
    u8 flags115;
    u8 unk116[90];
    f32 floorY;
} LaunchPoseWork;

extern Vec3 D_006D5628;
extern u8 gOptionsHalfRate[];

void Shot_StepDropBelowFloor(LaunchPoseWork *e);

#endif

#else
#ifndef SHOT_POSE_H
#define SHOT_POSE_H

/* Shared types and declarations for shot pose drop effects. */

#include "common.h"
#include "enemy.h"
#include "enemy_hit.h"

typedef struct {
    u8 unk0[8];
    u8 step;
    u8 unk9[9];
    s16 timer3;
    u8 unk14[20];
    Enemy *owner;
    u8 unk2C[12];
    f32 pos[3];
    u8 unk44[12];
    Mat44 mtx;
    u8 unk90[48];
    f32 vel[3];
    f32 acc[3];
    u8 unkD8[61];
    u8 flags115;
    u8 unk116[90];
    f32 floorY;
} LaunchPoseWork;

extern Vec3 D_006D5628;
extern u8 gOptionsHalfRate[];

void Shot_StepDropBelowFloor(LaunchPoseWork *e);

#endif

#endif
