/* FILE 2 ONLY | include > enemy_type_41_update_and_start_f2.h */
#ifndef ENEMY_TYPE_41_UPDATE_AND_START_F2_H
#define ENEMY_TYPE_41_UPDATE_AND_START_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "options.h"
#include "enemy_brain_steps_f2.h"

/* A motion track, as far as whether it starts again at its end. */
typedef struct {
    u8 unk0[0x1B];
    u8 restart;         /* 0x1B */
    u8 unk1C[4];
} TrackRestart;

/* An enemy of type 41, as far as what its start sets. */
typedef struct {
    u8 unk0[0x1E4];
    TrackRestart tracks[8]; /* 0x200 */
    u8 unk2E4[0xBBC - 0x2E4];
    u8 variant;         /* 0xBD8 */
    u8 unkBBD[0xBF0 - 0xBBD];
    f32 pace;           /* 0xC0C */
    u8 unkBF4[0xD60 - 0xBF4];
    s16 unkD60;
    s16 unkD62;
    s16 unkD64;
    s16 unkD66;
    u8 unkD68[5];
    u8 unkD6D;
    u8 unkD6E;
} Enemy41AtStart;

extern EnemyRowByte D_0071A052[];
extern ActorF2 *D_0024B2EC;
extern u8 D_0024B2D4;
extern u8 D_0024B2D8;
extern f32 D_0024B2E4;
extern f32 D_0024B2E0;
extern u32 gEventFlags[];
extern void (*D_00750110[])(ActorF2 *);
extern u8 gFrameStep;
extern ActorF2 *D_0024B2C4;
extern DrawObjFull gPlayers[];
extern EnemyRowByte gEnemySetsStartDelay[];
extern f32 D_007501C0[];
extern s16 D_0024B2D0;
extern s16 D_0024B2F8;

f32 Math_SafeSqrt(f32 x);
void Enemy41_Update();
f32 Thing_GetPlayerDistance();
void Enemy_UpdatePlayerInterest(Thing *, f32, s32, f32, s32);
s32 Enemy41_TakeHitB();
void Enemy_DecayKnockDown();
void send_once_actor_event_from_four_scenario_tables_candidate();
void Actor_MoveByMotionStep();
void Char_RotatedDisplacement();
void *memset();
void Enemy41_TurnHeadToTargetB();
void enqueue_work_pointer_with_tags2_7();
void Npc_ApplyBoneAngles2();
void conditionally_encode_actor_action_and_flush_changed_record_candidate();
void func_00701F10(Thing *, s32, u8, f32, f32);
u8 Enemy_FindFirstPlayerInPlay(Thing *t);
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_00708360(Thing *, s32, u8, f32, f32);
void clear_active_byte_zero_for_both_actor_animation_track_banks();

void Enemy41_UpdateB(ActorF2 *o);
void Enemy41_Start(ActorF2 *o);
void Enemy41_StartB(ActorF2 *o);

#endif
