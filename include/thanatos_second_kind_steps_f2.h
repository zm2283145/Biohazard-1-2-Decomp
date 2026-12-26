/* FILE 2 ONLY | include > thanatos_second_kind_steps_f2.h */
#ifndef THANATOS_SECOND_KIND_STEPS_F2_H
#define THANATOS_SECOND_KIND_STEPS_F2_H

#include "common.h"
#include "thing.h"
#include "object.h"
#include "actor_f2.h"
#include "row_views_f2.h"

extern FourFloats **D_007350EC[];
extern u8 gFrameStep;
extern s16 D_0070951C[];
extern s16 D_0074DD76[];
extern s16 D_24A370[4];
extern ActorF2 *D_0024B298;
extern f32 D_0024B290;
extern f32 D_0024B28C;
extern f32 D_0024B288;
extern s16 D_007094F0[];
extern u8 D_007092F0[][2][16][4];
extern u8 D_0024B29C;
extern s16 D_0024B2A4;

s32 Thing_PickTarget(Thing *t, s32 a);
s8 Nav_NeighbourToward(f32 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 Thing_IsInView();
u16 random_number(s32 n);
void or_primary_animation_track_flags_82();
void attach_contact_descriptor_from_three_banks_to_owner_packet();
void Enemy_RecoverFromHit();
s16 Enemy_TurnTowardPosF2(Thing *t, void *goal, s16 step, u16 view, s8 b);
s32 func_006DE5A0();
void clear_active_byte_zero_for_both_actor_animation_track_banks();
s32 func_006D2B30();
s32 Thanatos_ScriptedTryRetarget();
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
s32 Scr_PickRangeAction();
s8 func_006D4040();
f32 Math_SafeSqrt(f32 x);
s8 Nav_NextPoint();
s32 func_006D2C20();
s32 func_006D4380();

void Thanatos_PickActionFromTable(ActorF2 *o);
void Thanatos_ScriptedPatrolWalkStep(ActorF2 *o);
void Thanatos_ScriptedRouteAheadStep(ActorF2 *o);
void Thanatos_ScriptedChaseWalkStep(ActorF2 *o);
void Thanatos_StepRunAfterTargetB(ActorF2 *o);

#endif
