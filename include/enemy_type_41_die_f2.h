/* FILE 2 ONLY | include > enemy_type_41_die_f2.h */
#ifndef ENEMY_TYPE_41_DIE_F2_H
#define ENEMY_TYPE_41_DIE_F2_H

#include "common.h"
#include "object.h"
#include "thing.h"
#include "actor_f2.h"
#include "row_views_f2.h"
#include "parts_model_f2.h"

/* A short of an enemy set's row. */
typedef struct {
    s16 v;
    u8 unk2[0x5E];
} EnemyRowHalf;

extern ActorF2 *D_0024B2E8, *D_0024B2C0;
extern f32 D_00249154, D_002492A4;
extern u32 gEventFlags[];
extern u16 gOptionsScenario[];
extern EnemyRowByte gEnemySetsDead[];
extern EnemyRowHalf D_0071A04C[];
extern s16 D_0071A0D4[8];

s8 tick_actor_animation_tracks_candidate(DrawObjFull *, f32);
void func_00708360(Thing *, s32, u8, f32, f32);
void func_00701F10(Thing *, s32, u8, f32, f32);
void Enemy_RunHitReaction();
void Player_CountHit();
void EvFlag_PutAsOurs();
void clear_active_byte_zero_for_both_actor_animation_track_banks();
void spawn_scaled_effect_by_table(f32 *, s32, f32);
void request_spatial_actor_sound_bank12();
void Enemy41_TiltToFloor(ActorF2 *o, s8 back, s16 step, f32 ahead, f32 behind);

void Enemy41_StepDie(ActorF2 *o);
void Enemy41_StepDieB(ActorF2 *o);

#endif
