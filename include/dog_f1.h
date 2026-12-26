#ifdef UPSTREAM_F2_PORT
/* FILE 1 ONLY | include > dog_f1.h */
#ifndef DOG_F1_H
#define DOG_F1_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "enemy_knock.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x828];
    Mat44 *jointMtx;
} DogModelBones;

typedef struct {
    u8 pad0[0xBA0];
    u32 targetFlags;
} DogTargetFlags;

typedef struct {
    u8 pad0[0xCD8];
    u8 knockBuf[0x34];
    f32 recoilVel[3];   /* 0xD0C */
} DogRecoilView;

extern f32 D_00239E14;
extern f32 kTwoPi;
extern u8 D_0023AB10[8];
extern u8 gFrameStep;
extern u8 gEnemySetTimer[];
extern Vec3 D_006DA988;
extern void (*gHitEffects[])(Thing *, s32);
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(DrawObjFull *o);
s32 Enemy_ApplyHitDamage(Thing *t, void *src, s16 cap);
void Dog_ChooseNextAction();
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
void Enemy_ForgetTargets(Thing *t);
void Knockback_StartRandomPair(u8 *pairs, Knock *slots);
void Net_ReportHit(DrawObjFull *o);
u16 random_number(s32 n);
void Enemy_StartReactionTimer(Thing *t);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
void Dog_StartAction(Thing *t, s32 act, s32 step);
void Dog_StartDown(Thing *t);
void Dog_StartJumpTimer(Thing *t, f32 height, f32 speed);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 blend);
s8 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);
s32 test_and_apply_related_actor_interaction_admission_candidate(
    Thing *t, DrawObjFull *target, u32 cone, s32 mode, f32 dist);
void *Enemy_FindAttacker(Thing *t);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 player);
u16 Enemy_GetRawPlayerAngle(Actor *t, s8 player);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void Dog_BiteHeldTarget(Thing *t);
void Dog_StepBallisticRecoil(Thing *t);
void Dog_LieDownAndTwitch();
void Dog_ChooseTargetAction(Thing *t);
s32 Dog_TakeHit(Thing *t);

#endif

#else
#ifndef DOG_F1_H
#define DOG_F1_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "enemy_knock.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x828];
    Mat44 *jointMtx;
} DogModelBones;

typedef struct {
    u8 pad0[VER(0xBA0, 0xBA0)];
    u32 targetFlags;
} DogTargetFlags;

typedef struct {
    u8 pad0[VER(0xCD8, 0xCD8)];
    u8 knockBuf[0x34];
    f32 recoilVel[3];   /* 0xD0C */
} DogRecoilView;

extern f32 D_00239E14;
extern f32 kTwoPi;
extern u8 D_0023AB10[8];
extern u8 gFrameStep;
extern u8 gEnemySetTimer[];
extern Vec3 D_006DA988;
extern void (*gHitEffects[])(Thing *, s32);
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(DrawObjFull *o);
s32 Enemy_ApplyHitDamage(Thing *t, void *src, s16 cap);
void Dog_ChooseNextAction(Thing *t);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
void Enemy_ForgetTargets(Thing *t);
void Knockback_StartRandomPair(u8 *pairs, Knock *slots);
void Net_ReportHit(DrawObjFull *o);
u16 random_number(s32 n);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
void Dog_StartAction(Thing *t, s32 act, s32 step);
void Dog_StartDown(Thing *t);
void Dog_StartJumpTimer(Thing *t, f32 height, f32 speed);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 blend);
s8 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);
s32 test_and_apply_related_actor_interaction_admission_candidate(
    Thing *t, DrawObjFull *target, u32 cone, s32 mode, f32 dist);
void *Enemy_FindAttacker(Thing *t);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 player);
u16 Enemy_GetRawPlayerAngle(Thing *t, s8 player);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void Dog_BiteHeldTarget(Thing *t);
void Dog_StepBallisticRecoil(Thing *t);
void Dog_LieDownAndTwitch(Thing *t);
void Dog_ChooseTargetAction(Thing *t);
s32 Dog_TakeHit(Thing *t);

#endif

#endif
