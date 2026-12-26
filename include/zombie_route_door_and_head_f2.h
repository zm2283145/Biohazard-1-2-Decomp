/* FILE 2 ONLY | include > zombie_route_door_and_head_f2.h */
#ifndef ZOMBIE_ROUTE_DOOR_AND_HEAD_F2_H
#define ZOMBIE_ROUTE_DOOR_AND_HEAD_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "effect.h"

/* An enemy, as far as the place of the next door and the one it goes to. */
typedef struct {
    u8 unk0[0xD60];
    Vec3 door;          /* 0xD60 */
    u8 unkD6C[0x18];
    Vec3 goal;          /* 0xD84 */
} RouteWalker;

/* A part of the head, as far as its size. */
typedef struct {
    u8 unk0[0x104];
    f32 atX;            /* 0x104 */
    f32 atY;            /* 0x108 */
    f32 atZ;            /* 0x10C */
} LookPart;

/* A bone, as far as its angles. */
typedef struct {
    u8 unk0[0x40];
    Mat44 at;           /* 0x40 */
    u8 unk80[0x90];
    f32 turnX;          /* 0x110 */
    f32 turnY;          /* 0x114 */
    f32 turnZ;          /* 0x118 */
} HeadBone;

/* The bones that turn the head. */
typedef struct {
    u8 unk0[0x2C];
    LookPart *look;     /* 0x2C */
    u8 unk30[0x20];
    HeadBone *head;     /* 0x50 */
} HeadParts;

/* A model, as far as its head. */
typedef struct {
    u8 unk0[0x820];
    HeadParts parts;
} ModelOfHead;

/* A character, as far as what turns its head. */
typedef struct {
    u8 unk0[4];
    u8 unk4;
    u8 unk5;
    u8 unk6[0x1EB];
    s8 eventA;          /* 0x1F1 */
    u8 unk1F2[0x1F];
    s8 eventB;          /* 0x211 */
    u8 unk212[0xBB3 - 0x212];
    u8 locks;           /* 0xBB3 */
    u8 unkBB4[0xCF8 - 0xBB4];
    s16 nowX;           /* 0xCF8 */
    s16 nowY;           /* 0xCFA */
    s16 nowZ;           /* 0xCFC */
} HeadActor;

extern f32 D_002492E0;

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 dist);
s8 Nav_NextPoint();
void Enemy_EnterState();
void activate_actor_animation_track_banks();
void flCalcTransSISub(FlBone *, f32 *, f32, f32, f32);

void Zombie_StepGoToRouteDoor(ActorF2 *o);
void Zombie_TurnHeadBy(DrawObjFull *o, s16 *turn);

#endif
