#ifndef SCISSORTAIL_H
#define SCISSORTAIL_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"

typedef struct {
    u8 pad0[VER(3368, 3392)];
    f32 floorY;              /* 0xD28 / 0xD40 */
    u8 padD2C[2];
    u8 probeIndex;           /* 0xD2E / 0xD46 */
    u8 probeActive;          /* 0xD2F / 0xD47 */
} ScissortailWork;

extern f32 D_00239E14;
extern s32 D_0023BED8;
extern u8 D_0023BF7C;
extern Vec3 D_006DE6C0[];
extern f32 D_006F4DC0[][3];
extern EnemySet D_0071A030[];

void activate_actor_animation_track_banks(DrawObjFull *o);
s32 admit_room_owned_actor_record_flag_then_select_related_target_by_score(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void derive_actor_ballistic_duration_from_global_acceleration_height_and_initial_velocity(Thing *t, f32 h, f32 v);
f32 func_00341860(f32 x);
s16 func_00346C50(const f32 *from, const f32 *to);
void func_006050D0(Thing *t);
void func_006290E0(Thing *t, s32 act, s32 step);
void func_0062A8A0(Thing *t);
s16 heading_to_target_aligned(void *v, f32 *target);
u16 random_number(s32 n);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(Thing *t);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void Scissortail_WalkRoute(Thing *t);
void Scissortail_TurnAway(Thing *t);
void Scissortail_GoToProbePoint(Thing *t);
void Scissortail_DropInOnTarget(Thing *t);

#endif
