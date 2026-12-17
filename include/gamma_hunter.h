#ifndef GAMMA_HUNTER_H
#define GAMMA_HUNTER_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "vu0.h"
#include "enemy_knock.h"

typedef union GammaMotionPair {
    u128 q;
    s32 m[2][2];
} GammaMotionPair;

typedef struct {
    u8 pad0[3328];
    f32 savedFloorY;    /* 0xD00: last valid ground floor height */
} GammaHunterView;

extern f32 D_00239E18;
extern Vec4f *D_0023AB70[];
extern u8 D_0023BF7C;
extern Vec3 D_006D6330;
typedef struct {
    f32 s[6][2];
} GammaScaleTable;

extern Vec3 D_006D6340;
extern GammaScaleTable D_006D6360;
extern s32 D_0023BED8;
extern u16 D_003065AA[];
extern GammaMotionPair D_006D62F0;
extern Vec3 D_006D63B0;
extern f32 D_006F4DC0[][3];

void activate_actor_animation_track_banks(DrawObjFull *o);
void choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(Thing *t);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s16 func_00346C50(const f32 *from, const f32 *to);
void func_0057E760(Thing *t, s32 a);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 restart);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void reset_actor_family_to_primary_one_with_random_idle_choice_candidate(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(Thing *t, s32 motion, f32 start);
void set_actor_family_primary_substate_and_reinitialize_phase_timer(Thing *t, s32 a, s32 b);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);

void GammaHunter_GlideToSavedSpot(Thing *t);
void GammaHunter_IdleCycle(Thing *t);
void GammaHunter_GrabSwallowFront(Thing *t);
void GammaHunter_GrabSwallowJump(Thing *t);
void GammaHunter_ApplyRootMotion(Thing *t);
void GammaHunter_UpdateWaterFloor(Thing *t);
void GammaHunter_WalkRoute(Thing *t);
void GammaHunter_ChaseTarget(Thing *t);
void GammaHunter_FinishFall(Thing *t);
typedef struct {
    u8 pad0[0xD04];
    f32 pullVel[3];     /* 0xD04 */
} GammaPullView;

extern u8 D_0023A830[8];
extern Vec3 D_006D6320;
extern void (*D_006F74F0[])(Thing *, s32);
extern EnemySet D_0071A030[];

s32 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(Thing *t, void *src, s16 cap);
s32 bind_cached_target(Thing *t, u8 slot);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void func_003405D0(f32 *out, const f32 *v, f32 s);
void initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(u8 *pairs, Knock *slots);
void Net_ReportHit(DrawObjFull *o);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
    f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 a, s32 *kind);
void *Thing_GetHeldObject(Thing *t);
u16 Thing_GetPlayerAngle(Thing *t, s8 player);

void GammaHunter_CheckWaterEdge(Thing *t);
s32 GammaHunter_TakeHit(Thing *t);
void GammaHunter_StepSwallowPull(Thing *t);

#endif
