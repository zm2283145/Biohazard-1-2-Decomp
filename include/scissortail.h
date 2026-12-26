#ifdef UPSTREAM_F2_PORT
#ifndef SCISSORTAIL_H
#define SCISSORTAIL_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "model.h"
#include "vu0.h"

typedef struct {
    u8 pad0[VER(0xBA0, 0xBB8)];
    u32 targetFlags;
} ScissortailTargetView;

typedef struct {
    u8 pad0[VER(3328, 3352)];
    f32 surfaceNormal[3];    /* 0xD00 / 0xD18 */
    f32 surfacePoint[3];     /* 0xD0C / 0xD24 */
    f32 alignment[4];        /* 0xD18 / 0xD30 */
    f32 floorY;              /* 0xD28 / 0xD40 */
    union { u8 padD2C[2]; s16 savedMotion; };
    u8 probeIndex;           /* 0xD2E / 0xD46 */
    u8 probeActive;          /* 0xD2F / 0xD47 */
} ScissortailWork;

typedef struct HeadingView HeadingView;
typedef struct HitThing HitThing;

extern f32 kTinyX;
extern f32 D_00239D30;
extern u16 gOptionsScenario[];
extern u16 gOptionsRoom[];
extern u32 gEventFlags[];
extern Vec3 D_006DE720;
extern Vec3 D_006DE790;
extern Vec3 D_006DE7D0;
extern f32 D_00239D7C;
extern f32 D_00239E14;
extern f32 kTwoPi;
extern s32 gNavNodeCount;
extern u8 gFrameStep;
extern Vec3 D_006DE6C0[];
extern Vec3 D_006DE710;
extern Vec3 D_006DE7A0;
extern f32 gEnemySpeeds[][3];
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(DrawObjFull *o);
s32 admit_room_owned_actor_record_flag_then_select_related_target_by_score(Thing *t);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *n, s8 mode);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void derive_actor_ballistic_duration_from_global_acceleration_height_and_initial_velocity(Thing *t, f32 h, f32 v);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
f32 Math_SafeSqrt(f32 x);
s16 func_00346C50(const f32 *from, const f32 *to);
void Enemy_ForgetTargets(Thing *t);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);
void func_0062ECA0(Thing *t);
void Scissortail_TurnFromWallAhead(Thing *t);
s16 heading_to_target_aligned(HeadingView *v, f32 *target);
u16 random_number(s32 n);
void Char_BounceHeadingOffWall(Thing *t, f32 *v);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(Thing *t);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
s32 Grid_ShortenSegment(
    f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 a, s32 *kind);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 idx);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

f32 Coll_GetFloorHeight(f32 *pos, u8 *kind, s32 want);
void map_signed_response_kind_to_motion8_9_or_zero_and_activate(Thing *t, s8 kind);
void *memset(void *p, s32 c, u32 n);
u8 *Zone_FindContainingPoint(s32 idx, f32 *pos);
void snap_actor_to_support(DrawObjFull *o);

void Scissortail_LaunchOffWall(Thing *t);
void Scissortail_StepSurfaceTurn(Thing *t);
void Scissortail_CheckRoom12Gate(Thing *t);
void Scissortail_PitchToSlope(Thing *t);
void Scissortail_ChooseTargetAction(Thing *t);
void Scissortail_KnockbackAndFall(Thing *t);
void Scissortail_StepBackAndFall(Thing *t);
void Scissortail_WalkRoute(Thing *t);
void Scissortail_TurnAway(Thing *t);
void Scissortail_GoToProbePoint(Thing *t);
void Scissortail_DropInOnTarget(Thing *t);
void Scissortail_LeapInAndLand(Thing *t);
s32 Scissortail_ClingToWall(Thing *t);

extern CardinalPts D_006DE730;
extern CardinalPts D_006DE760;

s16 Scissortail_ProbeNearestWall();

#endif

#else
#ifndef SCISSORTAIL_H
#define SCISSORTAIL_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "model.h"
#include "vu0.h"

typedef struct {
    u8 pad0[VER(0xBA0, 0xBB8)];
    u32 targetFlags;
} ScissortailTargetView;

typedef struct {
    u8 pad0[VER(3328, 3352)];
    f32 surfaceNormal[3];    /* 0xD00 / 0xD18 */
    f32 surfacePoint[3];     /* 0xD0C / 0xD24 */
    f32 alignment[4];        /* 0xD18 / 0xD30 */
    f32 floorY;              /* 0xD28 / 0xD40 */
    u8 padD2C[2];
    u8 probeIndex;           /* 0xD2E / 0xD46 */
    u8 probeActive;          /* 0xD2F / 0xD47 */
} ScissortailWork;

typedef struct HeadingView HeadingView;
typedef struct HitThing HitThing;

extern f32 kTinyX;
extern f32 D_00239D30;
extern u16 gOptionsScenario[];
extern u16 gOptionsRoom[];
extern u32 gEventFlags[];
extern Vec3 D_006DE720;
extern Vec3 D_006DE790;
extern Vec3 D_006DE7D0;
extern f32 D_00239D7C;
extern f32 D_00239E14;
extern f32 kTwoPi;
extern s32 gNavNodeCount;
extern u8 gFrameStep;
extern Vec3 D_006DE6C0[];
extern Vec3 D_006DE710;
extern Vec3 D_006DE7A0;
extern f32 gEnemySpeeds[][3];
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(DrawObjFull *o);
s32 admit_room_owned_actor_record_flag_then_select_related_target_by_score(Thing *t);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *n, s8 mode);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void derive_actor_ballistic_duration_from_global_acceleration_height_and_initial_velocity(Thing *t, f32 h, f32 v);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
f32 Math_SafeSqrt(f32 x);
s16 func_00346C50(const f32 *from, const f32 *to);
void Enemy_ForgetTargets(Thing *t);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);
void Scissortail_BuildMatrixAndMove(Thing *t);
void Scissortail_TurnFromWallAhead(Thing *t);
s16 heading_to_target_aligned(HeadingView *v, f32 *target);
u16 random_number(s32 n);
void Char_BounceHeadingOffWall(Thing *t, f32 *v);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(Thing *t);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
s32 Grid_ShortenSegment(
    f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 a, s32 *kind);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 idx);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

f32 Coll_GetFloorHeight(f32 *pos, u8 *kind, s32 want);
void map_signed_response_kind_to_motion8_9_or_zero_and_activate(Thing *t, s8 kind);
void *memset(void *p, s32 c, u32 n);
u8 *Zone_FindContainingPoint(s32 idx, f32 *pos);
void snap_actor_to_support(DrawObjFull *o);

void Scissortail_LaunchOffWall(Thing *t);
void Scissortail_StepSurfaceTurn(Thing *t);
void Scissortail_CheckRoom12Gate(Thing *t);
void Scissortail_PitchToSlope(Thing *t);
void Scissortail_ChooseTargetAction(Thing *t);
void Scissortail_KnockbackAndFall(Thing *t);
void Scissortail_StepBackAndFall(Thing *t);
void Scissortail_WalkRoute(Thing *t);
void Scissortail_TurnAway(Thing *t);
void Scissortail_GoToProbePoint(Thing *t);
void Scissortail_DropInOnTarget(Thing *t);
void Scissortail_LeapInAndLand(Thing *t);
s32 Scissortail_ClingToWall(Thing *t);

extern CardinalPts D_006DE730;
extern CardinalPts D_006DE760;

s16 Scissortail_ProbeNearestWall();

#endif

#endif
