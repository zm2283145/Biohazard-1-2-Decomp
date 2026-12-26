/* FILE 2 ONLY | include > thanatos_strike_and_die_f2.h */
#ifndef THANATOS_STRIKE_AND_DIE_F2_H
#define THANATOS_STRIKE_AND_DIE_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

extern DrawObjFull gPlayers[];
extern u8 gFrameStep;
extern EnemyRowByte gEnemySetsDead[];
extern ActorF2 *D_0024B294;    /* who hit it last */
extern s16 D_00709540[];    /* the motion that turns it */
extern EnemyRowShort D_0071A04C[];
extern ActorF2 *D_0024B298;    /* its target */

u16 random_number(s32 n);
void EvFlag_PutAsOurs(s32 id, s32 on);
void Player_CountHit();
void Enemy_RunHitReaction();
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s32 Enemy_CanTargetPlayerF2();
void flmatInit33();
s32 func_006DE5A0();

s32 Thanatos_ScriptedTryRetarget();
void Thanatos_StepDieB(ActorF2 *o);

#endif
