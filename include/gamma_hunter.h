#ifndef GAMMA_HUNTER_H
#define GAMMA_HUNTER_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "vu0.h"

typedef union GammaMotionPair {
    u128 q;
    s32 m[2][2];
} GammaMotionPair;

extern f32 D_00239E18;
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

void GammaHunter_IdleCycle(Thing *t);
void GammaHunter_WalkRoute(Thing *t);
void GammaHunter_ChaseTarget(Thing *t);
void GammaHunter_FinishFall(Thing *t);
void GammaHunter_CheckWaterEdge(Thing *t);

#endif
