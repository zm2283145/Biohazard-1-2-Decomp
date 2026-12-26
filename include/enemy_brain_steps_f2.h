/* FILE 2 ONLY | include > enemy_brain_steps_f2.h */
#ifndef ENEMY_BRAIN_STEPS_F2_H
#define ENEMY_BRAIN_STEPS_F2_H

#include "common.h"
#include "thing.h"
#include "actor_f2.h"
#include "player_head_look_f2.h"

extern u8 gFrameStep;
extern ActorF2 *D_0024B2C4;    /* the target of the brain being run */
extern u8 D_0024B2C8;
extern ActorF2 *D_0024B2EC;    /* the same, for the second brain */
extern u8 D_0024B2F0;
extern s16 D_0024B2F8;
extern u8 D_00750280[][4];    /* by chance: action, step, sub-step and the byte 0xD6B */
extern s16 D_0024A5D0[4];    /* how long to go on with it */
extern s32 D_00707D74[];
extern s32 D_24A324[];
extern BodySphere **D_007350EC[];    /* the spheres of this kind: [1] standing */
extern s32 D_00719FB0[];    /* by shape: the shadow */
extern s32 f2_D_0071A060[];    /* by shape: the hit shape */
extern BodySphere **D_007350E4[];    /* by shape: the sphere */
extern s16 D_0024B2D0;
extern u8 D_00750010[][4];    /* by chance: action, step and sub-steps */
extern s16 D_24A598[4];    /* how long to go on with it */
extern u8 D_00750200[][4];    /* the same, for the second brain */
extern SpeedRow gEnemySpeeds[];

s32 Player_OwnsActorRoom();
u16 random_number(s32 n);
s16 draw_signed_byte_row_value_divide_clock(u8 row);
s32 func_006DE5A0();
void func_006DDFB0();
s32 func_00708890();
s32 func_00701F00();
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Thing_RotateVector();
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 kind, s32 a, s32 *which);
s8 Enemy_FindPlayerInSight();
s32 func_00708950();
s32 func_00702650();
s8 Nav_NextPoint();
s16 Enemy_TurnTowardPosF2();

s32 Enemy_NoticeBrainTargetA(ActorF2 *o, s32 sight, f32 range);
s32 Enemy_NoticeBrainTargetB(ActorF2 *o, s32 sight, f32 range);
void Enemy_ChaseOrPickStepA(ActorF2 *o);
void Enemy_ChaseOrPickStepB(ActorF2 *o);
void Thanatos_PickAttackSecondCopy(ActorF2 *o);
void Enemy_ResetShapesAndDecide(ActorF2 *o);
void Enemy_RecoverFromHit(ActorF2 *o);
s32 Enemy_IsWayToPointBlockedA(ActorF2 *o, f32 side);
void Enemy_WalkToSavedPoint(ActorF2 *o);

#endif
