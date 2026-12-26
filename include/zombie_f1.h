#ifdef UPSTREAM_F2_PORT
/* FILE 1 ONLY | include > zombie_f1.h */
#ifndef ZOMBIE_F1_H
#define ZOMBIE_F1_H

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "character.h"
#include "vu0.h"
#include "zombie_home.h"
#include "zombie_script_f1.h"

typedef struct WaitEnemy WaitEnemy;

typedef struct {
    u8 pad0[3452];
    u8 slopeStep;       /* 0xD7C: current slope idle variant (0 flat, 1 uphill, 2 downhill) */
} ZombieInclineView;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} ZombieShortVec;

typedef struct {
    u8 pad0[0xBA0];
    u32 targetFlags;
} ZombieTargetFlagsView;

typedef struct {
    u8 pad0[0xD58];
    u8 scriptReset;     /* 0xD58 */
    u8 padD59[0xD7C - 0xD59];
    u8 slopeStep;       /* 0xD7C */
} ZombieInitInclineView;

typedef struct {
    s16 waitIdx;
    u8 pad2[0x5E];
} EnemySetWaitRow;

extern ZombieShortVec *D_0023AD48[2];
extern f32 kTwoPi;
extern u8 gFrameStep;
extern ZombieShortVec *D_006E4E60[];
extern Vec3 D_006E5548;
extern f32 gEnemySpeeds[][3];
extern u32 gEventFlags[];
extern s16 gZombieWaitTimes[]; /* frames a zombie waits or walks in, by its room record's row */
extern EnemySet gEnemySets[];
extern EnemySetWaitRow D_0071A06E[];

void activate_actor_animation_track_banks(DrawObjFull *o);
/* match: empty parameter list passes u8 link without pointer cast disagreement. */
void Zombie_FinishRouteToDoor();
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
/* match: empty parameter list preserves C89 s16 sign-extension while agreeing with geom.c. */
f32 func_003400C0();
f32 func_00340100();
f32 Math_SafeSqrt(f32 x);
s16 func_00346C50(const f32 *a, const f32 *b);
void Zombie_RunScriptCommand(Thing *t);
void Zombie_SetWait(WaitEnemy *t);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 start);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void Enemy_SetEventCode(Thing *t, s32 a);
/* match: empty parameter list preserves C89 s16 sign-extension while agreeing with collision.c. */
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate();
u16 random_number(s32 n);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
s32 resolve_interaction_pose_through_two_id_banks_candidate(u8 id, Character *t, f32 *pos, s32 *yaw, s32 mode);
void Enemy_EndAction(Thing *t);
void Zombie_AlignPoseToSlope();
void Enemy_EnterState(
    Thing *t, s32 act, s32 step);
s32 Zombie_ChooseActionByTargetHeight(Thing *t);
void Zombie_ChooseGoToTargetStep(Thing *t);
s32 Zombie_IsDeadToRespawn(Thing *t);
s32 Zombie_CanChaseTarget(Thing *t);
void Thing_RotateVector(Thing *t, f32 *in, f32 *out);
s32 Enemy_TakeTouchedAsTarget(Thing *t);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 step);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *a, u8 *b, u8 *c);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 mask);

void Zombie_ApproachDetourGoal(Thing *t);
void Zombie_HoldSetOffset(Thing *t);
void Zombie_StandUp(Thing *t);
void Zombie_SwitchIdleByIncline(Thing *t);
s32 Zombie_RunScriptOp(Thing *t);
void Zombie_ChaseInHomeCircle(Thing *t);
void Zombie_HoldDoorAndStepToSpot(Thing *t);
void Zombie_WaitSlopeAndCrossDoor(Thing *t);
void Zombie_SetMotion(Thing *t, s32 motion, s8 start);
void Enemy_ResetColour(Thing *t);
void Enemy_SaveStateAndEndAction(Thing *t);

void Zombie_ChooseBaseAction(Thing *t);
void Zombie_TickScriptWait(Thing *t);
void Zombie_WaitInitialIncline(Thing *t);

#endif

#else
#ifndef ZOMBIE_F1_H
#define ZOMBIE_F1_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "character.h"
#include "vu0.h"
#include "zombie_home.h"
#include "zombie_script_f1.h"

typedef struct WaitThing WaitThing;

typedef struct {
    u8 pad0[VER(3452, 3452)];
    u8 slopeStep;       /* 0xD7C: current slope idle variant (0 flat, 1 uphill, 2 downhill) */
} ZombieInclineView;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} ZombieShortVec;

typedef struct {
    u8 pad0[VER(0xBA0, 0xBA0)];
    u32 targetFlags;
} ZombieTargetFlagsView;

typedef struct {
    u8 pad0[VER(0xD58, 0xD58)];
    u8 scriptReset;     /* 0xD58 */
    u8 padD59[0xD7C - 0xD59];
    u8 slopeStep;       /* 0xD7C */
} ZombieInitInclineView;

typedef struct {
    s16 waitIdx;
    u8 pad2[0x5E];
} EnemySetWaitRow;

extern ZombieShortVec *D_0023AD48[2];
extern f32 kTwoPi;
extern u8 gFrameStep;
extern ZombieShortVec *D_006E4E60[];
extern Vec3 D_006E5548;
extern f32 gEnemySpeeds[][3];
extern u32 gEventFlags[];
extern s16 D_006E5650[];
extern EnemySet gEnemySets[];
extern EnemySetWaitRow D_0071A06E[];

void activate_actor_animation_track_banks(DrawObjFull *o);
/* match: empty parameter list passes u8 link without pointer cast disagreement. */
void Zombie_FinishRouteToDoor();
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
/* match: empty parameter list preserves C89 s16 sign-extension while agreeing with geom.c. */
f32 func_003400C0();
f32 func_00340100();
f32 Math_SafeSqrt(f32 x);
s16 func_00346C50(const f32 *from, const f32 *to);
void Zombie_RunScriptCommand(Thing *t);
void Zombie_SetWait(WaitThing *t);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 start);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void Enemy_SetEventCode(Thing *t, s32 a);
/* match: empty parameter list preserves C89 s16 sign-extension while agreeing with collision.c. */
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate();
u16 random_number(s32 n);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
s32 resolve_interaction_pose_through_two_id_banks_candidate(u8 id, Character *t, f32 *pos, s32 *yaw, s32 mode);
void Enemy_EndAction(Thing *t);
/* match: empty parameter list lets callers pass s8 or s32 while the definition takes s8 reverse. */
void Zombie_AlignPoseToSlope(Thing *t, s8 reverse);
void Enemy_EnterState(
    Thing *t, s32 act, s32 step);
s32 Zombie_ChooseActionByTargetHeight(Enemy *t);
void Zombie_ChooseGoToTargetStep(Thing *t);
s32 Enemy_HasNoHealthAndSetFlagged(Thing *t);
s32 Zombie_CanChaseTarget(Thing *t);
void Thing_RotateVector(Thing *t, f32 *in, f32 *out);
s32 Thing_TakeCandidateTarget(Thing *t);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 step);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *a, u8 *b, u8 *c);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 mask);

void Zombie_ApproachDetourGoal(Thing *t);
void Zombie_HoldSetOffset(Thing *t);
void Zombie_StandUp(Thing *t);
void Zombie_SwitchIdleByIncline(Thing *t);
s32 Zombie_RunScriptOp(Thing *t);
void Zombie_ChaseInHomeCircle(Thing *t);
void Zombie_HoldDoorAndStepToSpot(Thing *t);
void Zombie_WaitSlopeAndCrossDoor(Thing *t);
void Zombie_SetMotion(Thing *t, s32 motion, s8 start);
void Enemy_ResetColour(Thing *t);
void Enemy_SaveStateAndEndAction(Thing *t);

void Zombie_ChooseBaseAction(Thing *t);
void Zombie_TickScriptWait(Thing *t);
void Zombie_WaitInitialIncline(Thing *t);

#endif

#endif
