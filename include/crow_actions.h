#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > crow_actions.h */
#ifndef CROW_ACTIONS_H
#define CROW_ACTIONS_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "enemy_knock.h"

typedef struct {
    u8 pad0[VER(3328, 3352)];
    f32 speedX;              /* 0xD00 / 0xD18 */
    f32 speedY;              /* 0xD04 / 0xD1C */
    f32 speedZ;              /* 0xD08 / 0xD20 */
    s16 glideYaw;            /* 0xD0C / 0xD24 */
    s16 padD0E;
    f32 groundY;             /* 0xD10 / 0xD28 */
} CrowWork;

extern f32 kPointEight;
extern f32 kMinusOnePointEight;
extern u8 D_0023A928[8];
extern void *D_0023AC68[];
extern void (*gHitEffects[])(Thing *, s32);
extern u8 gFrameStep;
extern u32 gEventFlags[];
extern EnemySet gEnemySets[];

void Actor_SetTrackRestartMarks(DrawObjFull *o);
void Crow_TakeOffOrChooseNextStep(Thing *t);
void Actor_ClearTrackRestartMarks(Actor *o);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Enemy_SendChangedMessage(Thing *t, s32 a);
void EvFlag_PutAsOurs(s32 id, s32 on);
s8 flGetHierarchySI(f32 *pos, s8 prev);
/* match: empty parameter list preserves C89 s16 sign-extension while agreeing with geom.c. */
f32 Angle_Sin16();
f32 Angle_Cos16();
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Crow_SetMotion(Thing *t, s32 motion, f32 start);
void Nav_GetNodePos(f32 *out, s32 node);
u16 random_number(s32 n);
void Crow_ChooseNextMoveStep(Thing *t);
s16 Enemy_RollWaitFrames(u8 row);
void Crow_StartAction(Thing *t, s32 act, s32 step);
void SetVector(Vec3 *v, f32 x, f32 y, f32 z);
s32 Enemy_PickTarget(Thing *t, s32 range);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);

#ifdef VERSION_F1
s32 Enemy_ApplyHitDamage(Thing *t, void *src, s16 cap);
#endif
void Player_ClearFrameCounterD2C(DrawObjFull *o);
/* match: the function returns s16; its callers here were built against this declaration. */
void Crow_StartHurt(Thing *t, u8 k);
void func_005B45C0(Thing *t);
void Knockback_StartRandomPair(u8 *pairs, Knock *slots);
void Net_ReportHit(DrawObjFull *o);
void Enemy_StartReactionTimerAtStep(Thing *t, s32 keep);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
void Effect_SpawnFallingSpinners();
void *Enemy_FindAttacker(Thing *t);

void Crow_IdlePeckOrLook(Thing *t);
void Crow_DiveAndLand(Thing *t);
s32 Crow_TakeHit(Thing *t);
void Crow_DescendAndLand(Thing *t);
void Crow_DropAndTakeOff(Thing *t);
void Crow_RecoilAndFlyOff(Thing *t);
void Char_GetBonePos(DrawObjFull *o, u8 b, f32 *out);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);

void Crow_WaitReleaseTakeOff(Thing *t);
void Crow_PeckGrabbedPlayer(Thing *t);

#endif

#else
#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > crow_actions.h */
#ifndef CROW_ACTIONS_H
#define CROW_ACTIONS_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "enemy_knock.h"

typedef struct {
    u8 pad0[VER(3328, 3352)];
    f32 speedX;              /* 0xD00 / 0xD18 */
    f32 speedY;              /* 0xD04 / 0xD1C */
    f32 speedZ;              /* 0xD08 / 0xD20 */
    s16 glideYaw;            /* 0xD0C / 0xD24 */
    s16 padD0E;
    f32 groundY;             /* 0xD10 / 0xD28 */
} CrowWork;

extern f32 D_00239D4C;
extern f32 D_00239E48;
extern u8 D_0023A928[8];
extern void *D_0023AC68[];
extern void (*gHitEffects[])(Thing *, s32);
extern u8 gFrameStep;
extern u32 gEventFlags[];
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(DrawObjFull *o);
void Crow_TakeOffOrChooseNextStep(Thing *t);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Actor *o);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void EvFlag_PutAsOurs(s32 id, s32 on);
s8 flGetHierarchySI(f32 *pos, s8 prev);
/* match: empty parameter list preserves C89 s16 sign-extension while agreeing with geom.c. */
f32 func_003400C0();
f32 func_00340100();
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Crow_SetMotion(Thing *t, s32 motion, f32 start);
void Nav_GetNodePos(f32 *out, s32 node);
u16 random_number(s32 n);
void Crow_ChooseNextMoveStep(Thing *t);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void Crow_StartAction(Thing *t, s32 act, s32 step);
void SetVector(Vec3 *v, f32 x, f32 y, f32 z);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

#ifdef VERSION_F1
s32 Enemy_ApplyHitDamage(Thing *t, void *src, s16 cap);
#endif
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
/* match: the function returns s16; its callers here were built against this declaration. */
void Crow_StartHurt(Thing *t, u8 k);
void Crow_StartStrongHurt(Thing *t);
void Knockback_StartRandomPair(u8 *pairs, Knock *slots);
void Net_ReportHit(DrawObjFull *o);
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, s32 keep);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
void Crow_SpawnFeatherBurst();
void *Enemy_FindAttacker(Thing *t);

void Crow_IdlePeckOrLook(Thing *t);
void Crow_DiveAndLand(Thing *t);
s32 Crow_TakeHit(Thing *t);
void Crow_DescendAndLand(Thing *t);
void Crow_DropAndTakeOff(Thing *t);
void Crow_RecoilAndFlyOff(Thing *t);
void Char_GetBonePos(DrawObjFull *o, u8 b, f32 *out);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);

void Crow_WaitReleaseTakeOff(Thing *t);
void Crow_PeckGrabbedPlayer(Thing *t);

#endif

#else
#ifndef CROW_ACTIONS_H
#define CROW_ACTIONS_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "enemy_knock.h"

typedef struct {
    u8 pad0[VER(3328, 3352)];
    f32 speedX;              /* 0xD00 / 0xD18 */
    f32 speedY;              /* 0xD04 / 0xD1C */
    f32 speedZ;              /* 0xD08 / 0xD20 */
    s16 glideYaw;            /* 0xD0C / 0xD24 */
    s16 padD0E;
    f32 groundY;             /* 0xD10 / 0xD28 */
} CrowWork;

extern f32 D_00239D4C;
extern f32 D_00239E48;
extern u8 D_0023A928[8];
extern void *D_0023AC68[];
extern void (*gHitEffects[])(Thing *, s32);
extern u8 gFrameStep;
extern u32 gEventFlags[];
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(DrawObjFull *o);
void Crow_TakeOffOrChooseNextStep(Thing *t);
void clear_active_byte_zero_for_both_actor_animation_track_banks(DrawObjFull *o);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void EvFlag_PutAsOurs(s32 id, s32 on);
s8 flGetHierarchySI(f32 *pos, s8 prev);
/* match: empty parameter list preserves C89 s16 sign-extension while agreeing with geom.c. */
f32 func_003400C0();
f32 func_00340100();
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Crow_SetMotion(Thing *t, s32 motion, f32 start);
void Nav_GetNodePos(f32 *out, s32 node);
u16 random_number(s32 n);
void Crow_ChooseNextMoveStep(Thing *t);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void Crow_StartAction(Thing *t, s32 act, s32 step);
void SetVector(Vec3 *v, f32 x, f32 y, f32 z);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

#ifdef VERSION_F1
s32 Enemy_ApplyHitDamage(Thing *t, void *src, s16 cap);
#endif
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
s32 flip_cached_target_bearing_half_turn_and_return_signed16_candidate(Thing *t, Thing *target);
void Crow_StartHurt(Thing *t, u8 k);
void Crow_StartStrongHurt(Thing *t);
void Knockback_StartRandomPair(u8 *pairs, Knock *slots);
void Net_ReportHit(DrawObjFull *o);
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, s32 keep);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
void Crow_SpawnFeatherBurst(Thing *t, s32 mode);
void *Enemy_FindAttacker(Thing *t);

void Crow_IdlePeckOrLook(Thing *t);
void Crow_DiveAndLand(Thing *t);
s32 Crow_TakeHit(Thing *t);
void Crow_DescendAndLand(Thing *t);
void Crow_DropAndTakeOff(Thing *t);
void Crow_RecoilAndFlyOff(Thing *t);
void Char_GetBonePos(DrawObjFull *o, u8 b, f32 *out);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);

void Crow_WaitReleaseTakeOff(Thing *t);
void Crow_PeckGrabbedPlayer(Thing *t);

#endif

#endif

#endif
