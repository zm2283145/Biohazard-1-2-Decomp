#ifndef ZOMBIE_F1_H
#define ZOMBIE_F1_H

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "vu0.h"

typedef struct {
    u8 pad0[3452];
    u8 slopeStep;       /* 0xD7C: current slope idle variant (0 flat, 1 uphill, 2 downhill) */
} ZombieInclineView;

extern f32 D_00239E18;
extern u8 D_0023BF7C;
extern Vec3 D_006E5548;
extern f32 D_006F4DC0[][3];
extern EnemySet D_0071A030[];

void activate_actor_animation_track_banks(DrawObjFull *o);
f32 func_00341860(f32 x);
void func_00678E60(Thing *t, s32 motion, s8 start);
u16 random_number(s32 n);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
void sample_two_actor_joint_surface_heights_and_approach_incline_angles_candidate();
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
    Thing *t, s32 act, s32 step);
s32 select_actor_height_and_related_flag_action_transition_candidate(Enemy *t);
s32 test_actor_nonpositive_health_and_roster_status_one_candidate(Thing *t);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 Thing_TakeCandidateTarget(Thing *t);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void Zombie_ApproachDetourGoal(Thing *t);
void Zombie_HoldSetOffset(Thing *t);
void Zombie_StandUp(Thing *t);
void Zombie_SwitchIdleByIncline(Thing *t);

#endif
