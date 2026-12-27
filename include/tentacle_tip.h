#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > tentacle_tip.h */
#ifndef TENTACLE_TIP_H
#define TENTACLE_TIP_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "model.h"
#include "gamedecl.h"
#include "vu0.h"

typedef struct SndOwner SndOwner;

typedef struct {
    u8 pad0[ENM_VER(0xD00, 0xD18)];
    f32 fallVel[3];     /* 0xD00: horizontal and vertical velocity during a drop or fall */
    u8 attachPlayer;    /* 0xD0C: 1-based player index (0: none) */
    u8 attachNode;      /* 0xD0D: row of gTentacleAttachNodes */
} TentacleTipActor;

typedef struct {
    u8 pad0[2080];
    FlBone *bones[128]; /* 0x820 */
} TentacleModelView;

typedef struct {
    s32 bone;
    Vec3 offset;
} TentacleAttachNode;

typedef struct {
    s32 b[4];
} TentaclePairBones;

extern f32 kTwoPi;
extern void *D_0023ABF8[];
extern Thing *gEnemyList;
extern TentacleAttachNode gTentacleAttachNodes[];
extern TentaclePairBones gTentaclePairBones;
extern void *D_0023ABFC[];
extern ThingVec4 *D_0023AC00[];
extern u8 gFrameStep;
extern u16 gOptionsScenario[];
extern u16 gOptionsRoom[];
extern f32 D_003967D8[][15];
extern f32 gEnemySpeeds[][3];
extern EnemySet gEnemySets[];

void Actor_SetTrackRestartMarks(DrawObjFull *o);
void Enemy_StartRandomAction1Step(Thing *t);
void TentacleTip_ChooseAction(Thing *t);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Enemy_SendChangedMessage(Thing *t, s32 a);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
f32 Math_SafeSqrt(f32 x);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
void TentacleTip_SetStepTimers(Thing *t);
void Enemy_ForgetTargets(Thing *t);
void TentacleTip_StartJumpOrFall(Thing *t, f32 h, f32 v);
u8 ItemActor_FindNearestToPos(f32 *pos, f32 *out);
void *memset(void *p, s32 c, u32 n);
f32 Enemy_GetScale(Thing *t);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
void TentacleTip_StartBaseMotion(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void Variant_KeepOrPickMotion(Thing *t, s32 motion, f32 start);
/* Both games. */
static inline void TentacleTip_SelectMotion(Thing *t, s32 motion, f32 start) {
    Variant_KeepOrPickMotion(t, motion, start);
}
void TentacleTip_StartActionSavingOld(Thing *t, s32 act, s32 step);
void spawn_linked_effects_72_73_74(DrawObjFull *o);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);

void Sound_StartFromBank(SndOwner *owner, s32 id, u8 table);
u8 Player_MashReductionThisFrame(DrawObjFull *o);
s8 Enemy_BothOnUnmarkedFloor(Thing *t);
s32 Char_CannotBeDisturbed(DrawObjFull *o);
s32 Enemy_HasTouchedCharacter(Thing *t);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 idx);

void TentacleTip_Init(Thing *t);
void TentacleTip_LeapAtTarget(Thing *t);
void TentacleTip_ClingAndBite(Thing *t);
void TentacleTip_RecoilAndDie(Thing *t);
void TentacleTip_LeapToItem(Thing *t);
s8 TentacleTip_PickAttachNode(Thing *t);
s8 TentacleTip_FollowAttachNode(Thing *t);
void TentacleTip_SeekItem(Thing *t);
void TentacleTip_FallDead(Thing *t);
void TentacleTip_ClimbOutAndDrop(Thing *t);
void TentacleTip_DropFromCeiling(Thing *t);
void TentacleTip_DropAndEnterRoom(Thing *t);
void TentacleTip_ApplyRootMotion(Thing *t);
void TentacleTip_CheckPoolFloor(Thing *t);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > tentacle_tip.h */
#ifndef TENTACLE_TIP_H
#define TENTACLE_TIP_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "model.h"
#include "gamedecl.h"
#include "vu0.h"

typedef struct SndOwner SndOwner;

typedef struct {
    u8 pad0[ENM_VER(0xD00, 0xD18)];
    f32 fallVel[3];     /* 0xD00: horizontal and vertical velocity during a drop or fall */
    u8 attachPlayer;    /* 0xD0C: 1-based player index (0: none) */
    u8 attachNode;      /* 0xD0D: row of gTentacleAttachNodes */
} TentacleTipActor;

typedef struct {
    u8 pad0[2080];
    FlBone *bones[128]; /* 0x820 */
} TentacleModelView;

typedef struct {
    s32 bone;
    Vec3 offset;
} TentacleAttachNode;

typedef struct {
    s32 b[4];
} TentaclePairBones;

extern f32 kTwoPi;
extern void *D_0023ABF8[];
extern Thing *gEnemyList;
extern TentacleAttachNode gTentacleAttachNodes[];
extern TentaclePairBones gTentaclePairBones;
extern void *D_0023ABFC[];
extern ThingVec4 *D_0023AC00[];
extern u8 gFrameStep;
extern u16 gOptionsScenario[];
extern u16 gOptionsRoom[];
extern f32 D_003967D8[][15];
extern f32 gEnemySpeeds[][3];
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(DrawObjFull *o);
void choose_variant_f_random_primary_one_state_zero_to_two_candidate(Thing *t);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(Thing *t);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
f32 Math_SafeSqrt(f32 x);
s16 func_00346C50(const f32 *a, const f32 *b);
void func_005B7E40(Thing *t);
void Enemy_ForgetTargets(Thing *t);
void initialize_variant_f_vertical_flight_count_from_height_candidate_005B85F0(Thing *t, f32 h, f32 v);
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
void *memset(void *p, s32 c, u32 n);
f32 read_category_resource_float_at_bba_index(Thing *t);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
void reset_variant_f_base_motion_with_action4_special_case_candidate(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(Thing *t, s32 motion, f32 start);
/* Both games. */
static inline void TentacleTip_SelectMotion(Thing *t, s32 motion, f32 start) {
    select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(t, motion, start);
}
void set_variant_f_action_state_and_initialize_counters_candidate(Thing *t, s32 act, s32 step);
void spawn_linked_effects_72_73_74(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void attach_contact_descriptor_from_three_banks_to_owner_packet(SndOwner *owner, s32 id, u8 table);
u8 calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(DrawObjFull *o);
s8 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);
s32 test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(DrawObjFull *o);
s32 Enemy_HasTouchedCharacter(Thing *t);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 idx);

void TentacleTip_Init(Thing *t);
void TentacleTip_LeapAtTarget(Thing *t);
void TentacleTip_ClingAndBite(Thing *t);
void TentacleTip_RecoilAndDie(Thing *t);
void TentacleTip_LeapToItem(Thing *t);
s8 TentacleTip_PickAttachNode(Thing *t);
s8 TentacleTip_FollowAttachNode(Thing *t);
void TentacleTip_SeekItem(Thing *t);
void TentacleTip_FallDead(Thing *t);
void TentacleTip_ClimbOutAndDrop(Thing *t);
void TentacleTip_DropFromCeiling(Thing *t);
void TentacleTip_DropAndEnterRoom(Thing *t);
void TentacleTip_ApplyRootMotion(Thing *t);
void TentacleTip_CheckPoolFloor(Thing *t);

#endif

#else
#ifndef TENTACLE_TIP_H
#define TENTACLE_TIP_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "model.h"
#include "gamedecl.h"
#include "vu0.h"

typedef struct SndOwner SndOwner;

typedef struct {
    u8 pad0[ENM_VER(0xD00, 0xD18)];
    f32 fallVel[3];     /* 0xD00: horizontal and vertical velocity during a drop or fall */
    u8 attachPlayer;    /* 0xD0C: 1-based player index (0: none) */
    u8 attachNode;      /* 0xD0D: row of gTentacleAttachNodes */
} TentacleTipActor;

typedef struct {
    u8 pad0[2080];
    FlBone *bones[128]; /* 0x820 */
} TentacleModelView;

typedef struct {
    s32 bone;
    Vec3 offset;
} TentacleAttachNode;

typedef struct {
    s32 b[4];
} TentaclePairBones;

extern f32 kTwoPi;
extern void *D_0023ABF8[];
extern Thing *gEnemyList;
extern TentacleAttachNode gTentacleAttachNodes[];
extern TentaclePairBones gTentaclePairBones;
extern void *D_0023ABFC[];
extern ThingVec4 *D_0023AC00[];
extern u8 gFrameStep;
extern u16 gOptionsScenario[];
extern u16 gOptionsRoom[];
extern f32 D_003967D8[][15];
extern f32 gEnemySpeeds[][3];
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(DrawObjFull *o);
void choose_variant_f_random_primary_one_state_zero_to_two_candidate(Thing *t);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(Thing *t);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
f32 Math_SafeSqrt(f32 x);
s16 func_00346C50(const f32 *from, const f32 *to);
void func_005B7E40(Thing *t);
void Enemy_ForgetTargets(Thing *t);
void initialize_variant_f_vertical_flight_count_from_height_candidate_005B85F0(Thing *t, f32 h, f32 v);
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
void *memset(void *p, s32 c, u32 n);
f32 read_category_resource_float_at_bba_index(Thing *t);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
void reset_variant_f_base_motion_with_action4_special_case_candidate(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
#ifdef VERSION_F2
void select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(Thing *t, s32 motion, f32 start);
/* File 2 only. */
static inline void TentacleTip_SelectMotion(Thing *t, s32 motion, f32 start) {
    select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(t, motion, start);
}
#else
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 motion, f32 start);
/* File 1 only. */
static inline void TentacleTip_SelectMotion(Thing *t, s32 motion, f32 start) {
    select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, motion, start);
}
#endif
void set_variant_f_action_state_and_initialize_counters_candidate(Thing *t, s32 act, s32 step);
void spawn_linked_effects_72_73_74(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void attach_contact_descriptor_from_three_banks_to_owner_packet(SndOwner *owner, s32 id, u8 table);
u8 calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(DrawObjFull *o);
s8 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);
s32 test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(DrawObjFull *o);
s32 Enemy_HasTouchedCharacter(Thing *t);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 idx);

void TentacleTip_Init(Thing *t);
void TentacleTip_LeapAtTarget(Thing *t);
void TentacleTip_ClingAndBite(Thing *t);
void TentacleTip_RecoilAndDie(Thing *t);
void TentacleTip_LeapToItem(Thing *t);
s8 TentacleTip_PickAttachNode(Thing *t);
s8 TentacleTip_FollowAttachNode(Thing *t);
void TentacleTip_SeekItem(Thing *t);
void TentacleTip_FallDead(Thing *t);
void TentacleTip_ClimbOutAndDrop(Thing *t);
void TentacleTip_DropFromCeiling(Thing *t);
void TentacleTip_DropAndEnterRoom(Thing *t);
void TentacleTip_ApplyRootMotion(Thing *t);
void TentacleTip_CheckPoolFloor(Thing *t);

#endif

#endif
