#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > crow_step_follow_target_f2.h */
#ifndef CROW_STEP_FOLLOW_TARGET_F2_H
#define CROW_STEP_FOLLOW_TARGET_F2_H

#include "object.h"
#include "thing.h"
#include "common.h"
#include "vu0.h"

/* A crow, as far as how it follows its target. */
typedef struct FollowingCrow {
    u8 unk0[4];
    u8 indoors;         /* 0x04 */
    u8 unk5[3];
    u8 act[4];          /* 0x08 */
    s16 timer0;         /* 0x0C */
    s16 timer1;         /* 0x0E */
    s16 timer2;         /* 0x10 */
    u8 unk12[0x24 - 0x12];
    struct FollowingCrow *target;/* 0x24 */
    u8 unk28[0x38 - 0x28];
    Vec3 pos;           /* 0x38 */
    u8 unk44[0x90 - 0x44];
    s16 rot[3];         /* 0x90 */
    u8 unk96[4];
    s16 turn;           /* 0x9A */
    s16 lastTurn;       /* 0x9C */
    u8 unk9E[0xCC - 0x9E];
    Vec3 lift;          /* 0xCC */
    u8 unkD8[0xBBD - 0xD8];
    u8 unkBBD;
    u8 unkBBE[0xBEC - 0xBBE];
    f32 targetDist;     /* 0xBEC */
    u8 unkBF0[4];
    s16 targetTurn;     /* 0xBF4 */
    u8 unkBF6[2];
    s16 turnRate;       /* 0xBF8 */
    u8 unkBFA[2];
    u8 before[2];       /* 0xBFC */
    u8 unkBFE[0xC60 - 0xBFE];
    Vec3 goal;          /* 0xC60 */
    u8 unkC6C[0xC9E - 0xC6C];
    u8 unkC9E;
    u8 unkC9F[0xCB6 - 0xC9F];
    s8 from;            /* 0xCB6 */
    u8 next;            /* 0xCB7 */
    u8 unkCB8[0xD28 - 0xCB8];
    f32 floor;          /* 0xD28 */
    u8 unkD2C[4];
    Vec3 lost;          /* 0xD30 */
    s16 keepTurning;    /* 0xD3C */
    u8 unkD3E;
    u8 lostTarget;      /* 0xD3F */
} FollowingCrow;

extern u8 D_0024B1D0;
extern f32 D_0047092C[];

void Crow_SetMotion(Thing *, s32, f32);
void Actor_SetTrackRestartMarks();
u16 random_number();
void request_spatial_actor_sound_bank12();
void Crow_MoveByMotionStepF2();
s32 Crow_ProbeForward(DrawObjFull *, f32 *, f32 *, s16, f32);
s16 Geom_HeadingTo();
f32 Math_SafeSqrt(f32);
s16 S16_ClampAbs();
s8 Actor_AdvanceMotionTracks(DrawObjFull *, f32);
void Effect_SpawnFallingSpinners();
s32 Enemy_PickTarget();
void Crow_ChooseActionF2();
f32 Coll_GetFloorHeight();

void Crow_StepFollowTarget(FollowingCrow *o);

#endif
#endif
