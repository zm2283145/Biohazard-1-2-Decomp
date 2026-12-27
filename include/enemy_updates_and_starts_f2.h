/* FILE 2 ONLY | include > enemy_updates_and_starts_f2.h */
#ifndef ENEMY_UPDATES_AND_STARTS_F2_H
#define ENEMY_UPDATES_AND_STARTS_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "object.h"
#include "thing.h"
#include "actord.h"
#include "actor_f2.h"
#include "effect.h"

/* A bone, as far as its place. */
typedef struct {
    u8 unk0[0x30];
    Vec3 pos;
} HeadPlace;

/* A model, as far as its head. */
typedef struct {
    u8 unk0[0x874];
    HeadPlace *head;
} ModelToHead;

/* An attack: its rows of chances and its kind. */
typedef struct {
    u8 unk0[2];
    s16 row;            /* 0x02 */
    u8 unk4[0xD];
    u8 kind;            /* 0x11 */
    u8 unk12[6];
    u8 row2;            /* 0x18 */
} HitRow;

/* Who hits, as far as its power. */
typedef struct {
    u8 unk0[0xBF0];
    f32 power;
} HitterPower;

/* Who is hit, as far as its stagger. */
typedef struct {
    u8 unk0[0x14E];
    u16 stagger;
} HitTaker;

extern u8 gFrameStep;
extern u32 gEventFlags[];
extern void (*D_0074EC20[])();    /* by action */
extern u8 D_0074EC10[];
extern Vec3 D_00750360[];    /* by variant: from the head */
extern f32 D_00239E14;    /* the size it starts with */
extern EnemyRowByte gEnemySetsDead[];
extern u8 D_0048C026[];
extern void (*D_0071A160[])();    /* by action */
extern u8 D_0071A148[];
extern ActorF2 *gEnemyList;
extern u8 D_00717400[];
extern EnemyRowShort D_0071A04C[];
extern u8 D_00717E90[];
extern u8 gGameDifficulty[];
extern u16 D_00737AD0[][4][8];    /* by row, difficulty and chance: the damage */
extern u16 D_00739A10[][4][8];    /* by row, difficulty and chance: the stagger */

u16 random_number(s32 n);
void Thing_UpdateTargetRelation();
void Enemy_DecayKnockDown();
s32 Enemy49_TakeHit();
void Enemy_InitStepTimer();
void conditionally_encode_actor_action_and_flush_changed_record_candidate();
void Char_SetPartVisibility();
void Char_RotatedDisplacement();
void enqueue_work_pointer_with_tags2_7();
void Enemy_RunKnockbacks();
void Actor_ApplyPush();
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed);
void Actor_StartTrackMotionSet2(DrawObjFull *o, s32 motion, u16 layer, f32 start, f32 blend);
s32 func_00709D40();
void func_003404F0();
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *, s32, f32, f32);
f32 read_category_resource_float_at_bba_index();
void EvFlag_PutAsOurs();
s16 func_00346C50(const f32 *a, const f32 *b);
void request_spatial_actor_sound_bank12();
void f2_func_00340310();
void func_00709C60(Thing *, s32, f32);
s32 Crow_TakeHitF2();
void Crow_StartStepTimersF2();
void Crow_ShowModelPartsF2();
void Crow_ApplyVelocityAndPush();
void *memset();
void Enemy_InitDifficultyTimer();
void func_0057A730();
void *Enemy_FindAttacker();
void clear_class_zero_actor_d2c_word_candidate();
s32 Enemy_ApplyHitDamage();
void refresh_actor_control_and_store_explicit_substate_candidate();

void Crow_UpdateF2(ActorF2 *o);
void Enemy49_Update(ActorF2 *o);
s32 Enemy48_TakeHit(ActorF2 *o);
void Enemy_StartHidden(ActorF2 *o);
void Enemy35_Start(ActorF2 *o);
s32 Hit_RollDamage(HitTaker *o, HitterPower *by, HitRow *row, u8 *kind);
void Enemy_StartOnType44(ActorF2 *o);
void Enemy_StepGrowOnType44(ActorF2 *o);
s8 Enemy_AdvanceTracksAndLoop(DrawObjFull *o, f32 speed);

#endif
