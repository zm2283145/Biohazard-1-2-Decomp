/* FILE 2 ONLY | include > enemy_type_44_swing_and_hit_f2.h */
#ifndef ENEMY_TYPE_44_SWING_AND_HIT_F2_H
#define ENEMY_TYPE_44_SWING_AND_HIT_F2_H

#include "enemy_type_44_spot_and_turn_f2.h"
#include "game.h"
#include "enemy_type_44_work_f2.h"
#include "common.h"

extern EnemyRowByte D_0071A069[];
extern u32 D_0024AFCC;
extern void (*gHitEffects[])();
extern EnemyRowByte D_00760670[];
extern EnemyRowByte gEnemySetsDead[];
extern u8 gFrameStep;
extern u8 D_24A5F8[8];

s32 get_first_room_owner();
u8 Char_IsOutOfGame();
f32 Thing_GetPlayerDistance();
void attach_contact_descriptor_from_three_banks_to_owner_packet();
void *Enemy_FindAttacker();
f32 Enemy44_HurtFirstPart();
void Enemy44_StartGlowChange();
void Enemy44_StartTrackMotion(DrawObjFull *o, s32 motion, u16 track, f32 start);
u16 random_number(s32 n);
void request_spatial_actor_sound_bank12();
void Knockback_StartRandomPair();
s32 Enemy_ApplyHitDamage();
s32 Enemy44_HurtSecondPart(ActorF2 *a, s32 all, s16 n);
void clear_class_zero_actor_d2c_word_candidate();
void Net_ReportHit();

void Enemy44_SwingSideArms(ActorF2 *o);
u8 Enemy44_TakeHit(ActorF2 *o);

#endif
