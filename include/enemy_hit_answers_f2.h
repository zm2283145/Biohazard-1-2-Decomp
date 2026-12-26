#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > enemy_hit_answers_f2.h */
#ifndef ENEMY_HIT_ANSWERS_F2_H
#define ENEMY_HIT_ANSWERS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"

extern EnemyRowByte gEnemySetsDead[];
extern u8 D_249CF0[2];
extern void (*gHitEffects[])();
extern u8 D_249728[2];
extern u8 D_249760[2];

void request_spatial_actor_sound_bank12();
/* match: declared here with a byte, as the original's caller saw it. */
void Enemy_StartReactionTimerAtStep(ActorF2 *o, u8 step);
void Knockback_StartRandomPair();
s32 Enemy_ApplyHitDamage();
void *Enemy_FindAttacker();
void Player_ClearFrameCounterD2C();
void Net_ReportHit();

s32 Enemy13_TakeHit(ActorF2 *o);
s32 Enemy35_TakeHit(ActorF2 *o);
s32 Enemy18_TakeHit(ActorF2 *o, ActorF2 *by);
s32 Enemy18_TakeHitVariantB(ActorF2 *o, ActorF2 *by);

extern u8 D_24A080[2];

u16 Enemy_GetPlayerAngleFromFacing();
void GiantSpider_StartDownAfterHit();
void GiantSpider_StartHitReaction();
u8 GiantSpider_TakeHit(ActorF2 *o);

#endif
#else
/* FILE 2 ONLY | include > enemy_hit_answers_f2.h */
#ifndef ENEMY_HIT_ANSWERS_F2_H
#define ENEMY_HIT_ANSWERS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"

extern EnemyRowByte gEnemySetsDead[];
extern u8 D_249CF0[2];
extern void (*gHitEffects[])();
extern u8 D_249728[2];
extern u8 D_249760[2];

void request_spatial_actor_sound_bank12();
/* match: declared here with a byte, as the original's caller saw it. */
void refresh_actor_control_and_store_explicit_substate_candidate(ActorF2 *o, u8 step);
void Knockback_StartRandomPair();
s32 Enemy_ApplyHitDamage();
void *Enemy_FindAttacker();
void clear_class_zero_actor_d2c_word_candidate();
void Net_ReportHit();

s32 Enemy13_TakeHit(ActorF2 *o);
s32 Enemy35_TakeHit(ActorF2 *o);
s32 Enemy18_TakeHit(ActorF2 *o, ActorF2 *by);
s32 Enemy18_TakeHitVariantB(ActorF2 *o, ActorF2 *by);

extern u8 D_24A080[2];

u16 Thing_GetPlayerAngleFromFacing();
void GiantSpider_StartDownAfterHit();
void GiantSpider_StartHitReaction();
u8 GiantSpider_TakeHit(ActorF2 *o);

#endif
#endif
