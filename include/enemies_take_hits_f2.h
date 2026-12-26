/* FILE 2 ONLY | include > enemies_take_hits_f2.h */
#ifndef ENEMIES_TAKE_HITS_F2_H
#define ENEMIES_TAKE_HITS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"

/* Two shorts: how far a push goes, at least and at most. */
typedef struct {
    s16 v[2];
} HalfPair;

extern u8 gFrameStep;
extern EnemyRowByte gEnemySetsDead[];
extern HalfPair D_249B28;
extern void (*gHitEffects[])();
extern ActorF2 *gCaterpillarAttacker;
extern s16 D_0073C57E[];
extern s16 D_0073C58A[];
extern s16 D_0073C59C[];
extern s16 D_0073C5A2[];
extern HalfPair D_249FC0;
extern HalfPair D_249AF0;

void request_spatial_actor_sound_bank12();
s32 Caterpillar_IsRoomOwner();
void EvFlag_PutAsOurs(s32 id, s32 on);
s16 func_00346C50();
void refresh_actor_control_and_store_explicit_substate_candidate();
void Knockback_StartRandomPair();
s32 Enemy_ApplyHitDamage();
s32 Zombie_IsDeadToRespawnF2();
void *Enemy_FindAttacker();
void clear_class_zero_actor_d2c_word_candidate();
void Player_CountHit();
void func_00346DE0();
s32 Enemy_SwitchTargetToAttacker();
void Net_ReportHit();

s32 Dog_TakeHit(ActorF2 *o);
s32 Enemy45_TakeHit(ActorF2 *o);
s32 Caterpillar_TakeHitF2(ActorF2 *o);

#endif
