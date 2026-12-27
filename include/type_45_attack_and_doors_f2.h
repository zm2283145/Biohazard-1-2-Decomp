#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > type_45_attack_and_doors_f2.h */
#ifndef TYPE_45_ATTACK_AND_DOORS_F2_H
#define TYPE_45_ATTACK_AND_DOORS_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "effect.h"
#include "common_update.h" /* match: Enemy_Notices as a whole word, as its caller saw it */

/* An enemy, as far as how it eases its head round. */
typedef struct {
    u8 unk0[0x34];
    void *model;        /* 0x34 */
    u8 unk38[0xD0C];
    s16 wait;           /* 0xD44 */
    s16 step[3];        /* 0xD46 */
    s16 now[3];         /* 0xD4C */
} HeadEaser;

/* A bone, as far as its angles. */
typedef struct {
    u8 unk0[0x110];
    f32 turn[3];
} BoneTurn;

/* A model's bones, each with two matrices. */
typedef struct {
    u8 unk0[0x820];
    Mat44 (*bones[0x20])[2];
} ModelBonePairs;

extern u16 gOptionsScenario[];
extern u16 gOptionsRoom[];
extern f32 D_00239D30;
extern Vec3 D_0071CD50;    /* how far ahead it goes */
extern Vec3 D_0071CD40;    /* how far behind the door it stands */

s32 Enemy_IsRunByThisMachine();
void Enemy45_SetStep();
u16 random_number(s32 n);
void Vec3_Add();
s32 Enemy_PickTarget();
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 dist);
s8 Nav_NextPoint();
void Enemy45_GoOnWithMotion();
/* match: Coll_IsBlockedOnGrid0 has no prototype here, as its caller saw it */
void Actor_RotateVector();
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
s32 Switch_GetStatus(s32 id);

s32 Enemy45_TryAttack(ActorF2 *o);
void Enemy45_StepAtDoor(ActorF2 *o);
void Enemy45_StepWalkToDoor(ActorF2 *o);
void Zombie_EaseHeadLook(HeadEaser *o, s16 *ang);

#endif
#else
/* FILE 2 ONLY | include > type_45_attack_and_doors_f2.h */
#ifndef TYPE_45_ATTACK_AND_DOORS_F2_H
#define TYPE_45_ATTACK_AND_DOORS_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "effect.h"

/* An enemy, as far as how it eases its head round. */
typedef struct {
    u8 unk0[0x34];
    void *model;        /* 0x34 */
    u8 unk38[0xD0C];
    s16 wait;           /* 0xD44 */
    s16 step[3];        /* 0xD46 */
    s16 now[3];         /* 0xD4C */
} HeadEaser;

/* A bone, as far as its angles. */
typedef struct {
    u8 unk0[0x110];
    f32 turn[3];
} BoneTurn;

/* A model's bones, each with two matrices. */
typedef struct {
    u8 unk0[0x820];
    Mat44 (*bones[0x20])[2];
} ModelBonePairs;

extern u16 gOptionsScenario[];
extern u16 gOptionsRoom[];
extern f32 D_00239D30;
extern Vec3 D_0071CD50;    /* how far ahead it goes */
extern Vec3 D_0071CD40;    /* how far behind the door it stands */

s32 Enemy_IsRunByThisMachine();
void Enemy45_SetStep();
u16 random_number(s32 n);
void func_003404F0();
s32 Thing_PickTarget();
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 dist);
s8 Nav_NextPoint();
void Enemy45_GoOnWithMotion();
/* match: Coll_IsBlockedOnGrid0 has no prototype here, as its caller saw it */
void Thing_RotateVector();
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
s32 Thing_Notices(Thing *t, void *p, s32 range, s32 mode,
                  f32 distance); /* match: its caller saw a whole word come back */

s32 Enemy45_TryAttack(ActorF2 *o);
void Enemy45_StepAtDoor(ActorF2 *o);
void Enemy45_StepWalkToDoor(ActorF2 *o);
void Zombie_EaseHeadLook(HeadEaser *o, s16 *ang);

#endif
#endif
