#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > neptune_shark.h */
#ifndef NEPTUNE_SHARK_H
#define NEPTUNE_SHARK_H

#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "enemy_angles.h"

extern f32 D_00239CF0;
extern f32 D_00239D14;
extern f32 D_00239E38;
extern void *D_0023B0B8[];
extern void *D_0023B0C0[];
extern Thing *gNeptuneTarget;
extern s16 gNeptuneLoop;

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
s32 Enemy_TakeTouchedAsTarget(Thing *t);
u8 Enemy_FindFirstPlayerInPlay(Thing *t);
s32 Thing_IsInView(Actor *t, f32 *to, u32 range);
s32 Enemy_TurnTowardPos(Thing *t, SeePos *pos, s32 a, u16 view,
                                                                                s8 frames);
void rotate_xyz_by_three_packed_signed16_angles_candidate(Angles16 ang, f32 *v, f32 *out);
void enqueue_work_pointer_with_tags2_7(Thing *t);
s32 Enemy_IsRunByThisMachine(Thing *t);

#ifdef VERSION_F1
s32 Neptune_TargetPlayerInAction21(Thing *t);
void Neptune_ResetForNextAttack(Thing *t);
void Neptune_StartIdleAction(Thing *t);
void Neptune_StartIdleOrAttackAction(Thing *t);
s32 Neptune_TakeHit(Thing *t);
void Neptune_SendActionOnline(Thing *t);

void Neptune_Init(Thing *t);
void Neptune_LungeAndBite(Thing *t);
void Neptune_SwimAndSpotTarget(Thing *t);
void Neptune_DieAndFloat(Thing *t);
#endif

/* Start one of the shark's animations (neptune_shark_start_motions_f1.c). unused is passed by every caller and never
   read. */
void Neptune_StartMotion(Thing *t, s32 motion, u32 blend, s32 unused, f32 start);

#endif

#else
#ifndef NEPTUNE_SHARK_H
#define NEPTUNE_SHARK_H

#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "enemy_angles.h"

extern f32 D_00239CF0;
extern f32 D_00239D14;
extern f32 D_00239E38;
extern void *D_0023B0B8[];
extern void *D_0023B0C0[];
extern Thing *D_0023BFAC;
extern s16 D_0023BFB0;

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
s32 Thing_TakeCandidateTarget(Thing *t);
u8 Enemy_FindFirstPlayerInPlay(Thing *t);
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
s32 periodically_recompute_target_heading_and_return_limited_turn_step_candidate(Thing *t, SeePos *pos, s32 a, u16 view,
                                                                                s8 frames);
void rotate_xyz_by_three_packed_signed16_angles_candidate(Angles16 ang, f32 *v, f32 *out);
void enqueue_work_pointer_with_tags2_7(Thing *t);
s32 Enemy_IsRunByThisMachine(Thing *t);

#ifdef VERSION_F1
s32 Neptune_TargetPlayerInAction21(Thing *t);
void Neptune_ResetForNextAttack(Thing *t);
void Neptune_StartIdleAction(Thing *t);
void Neptune_StartIdleOrAttackAction(Thing *t);
s32 Neptune_TakeHit(Thing *t);
void Neptune_SendActionOnline(Thing *t);

void Neptune_Init(Thing *t);
void Neptune_LungeAndBite(Thing *t);
void Neptune_SwimAndSpotTarget(Thing *t);
void Neptune_DieAndFloat(Thing *t);
#endif

#endif

#endif
