#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > zombie_hide_then_burst_up_f2.h */
#ifndef ZOMBIE_HIDE_THEN_BURST_UP_F2_H
#define ZOMBIE_HIDE_THEN_BURST_UP_F2_H

#include "common.h"
#include "vu0.h"
#include "actor_f2.h"
#include "object.h"
#include "thing.h"
#include "row_views_f2.h"
#include "zombie_player_interest.h"

extern EnemyRowByte gEnemySetsStartDelay[];
extern Vec3 D_00726C78;
extern u8 D_0024B1D0;

u16 random_number(s32 n);
void Zombie_SetMotion();
s8 Actor_AdvanceMotionTracks(DrawObjFull *, f32);
void Effect_SpawnGlint();
s32 Enemy_PickTarget();
f32 Math_SafeSqrt(f32);
void Enemy_ClearAndSendEvent();
void request_spatial_actor_sound_bank12();
f32 Coll_GetFloorHeight();
void Effect_StartThreeAroundPoint();
void Enemy_EnterAction();

void Zombie_StepHideThenBurstUp(ActorF2 *o);

#endif
#endif
