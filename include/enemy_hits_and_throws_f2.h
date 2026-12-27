/* FILE 2 ONLY | include > enemy_hits_and_throws_f2.h */
#ifndef ENEMY_HITS_AND_THROWS_F2_H
#define ENEMY_HITS_AND_THROWS_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

extern u8 gFrameStep;
extern EnemyRowByte gEnemySetsDead[];
extern EnemyRowByte D_0071A05A[];
extern EnemyRowByte gEnemySetsReleased[];
extern s32 D_00249AE0[];
extern s32 D_00249AE4[];
extern FourFloats *D_00249AE8[];
extern EnemyRowByte D_0071A054[];
extern ActorF2 *D_0024B294;    /* who hit it last */
extern s32 D_0024A324[];    /* its hit shape */
extern u8 D_24A340[2];    /* the two knockbacks */
extern void (*gHitEffects[])();
extern u8 D_2497A8[2];    /* the two knockbacks */

s16 Enemy_ScaleDifficultyWait(Thing *t, u8 p);
void request_spatial_actor_sound_bank12();
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void func_00595390(s16 a, u8 b, f32 d, s16 c, s32 mode);
void func_00701F10(Thing *, s32, u8, f32, f32);
void clear_active_byte_zero_for_both_actor_animation_track_banks();
void *Effect_SpawnWithCounter();
void func_00701FE0();
void func_003404F0();
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
void Knockback_StartRandomPair();
s32 Enemy_ApplyHitDamage();
void Enemy_StartIdleOrDeath();
void func_00562600();
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate();
void func_00346DE0();
s32 func_006D4410();
s32 Enemy_SwitchTargetToAttacker();
void Player_CountHit();
void func_006D4330();
void *Enemy_FindAttacker();
void clear_class_zero_actor_d2c_word_candidate();
u16 Thing_GetPlayerAngleFromFacing(Thing *t, s8 player);
void Net_ReportHit();
void Dog_StartJumpTimer(Thing *t, f32 height, f32 speed);
void Dog_StartDown();
void func_00708360(Thing *, s32, u8, f32, f32);
s8 flGetHierarchySI();
void Nav_GetNodePos();
void Enemy_ResetShapesAndDecide();

s32 Enemy16_TakeHit(ActorF2 *o);
s32 Thanatos_TakeHitB(ActorF2 *o);
void Dog_StepBallisticRecoilF2(ActorF2 *o);
void Enemy41_StepDropInB(ActorF2 *o);
void Enemy41_StepComeThroughDoor(ActorF2 *o);
void Enemy13_Start(ActorF2 *o);

#endif
