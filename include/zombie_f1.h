#ifndef ZOMBIE_F1_H
#define ZOMBIE_F1_H

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "character.h"
#include "vu0.h"
#include "zombie_home.h"

typedef struct WaitThing WaitThing;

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
    u8 pad0[0xAD0];
    u8 link;            /* 0xAD0 */
    u8 padAD1[0xD48 - 0xAD1];
    Vec3 spotPos;       /* 0xD48 */
    u8 padD54[0xD5C - 0xD54];
    s16 *cursor;        /* 0xD5C */
    s16 op;             /* 0xD60 */
    s16 arg0;           /* 0xD62 */
    s16 arg1;           /* 0xD64 */
    s16 arg2;           /* 0xD66 */
    s16 arg3;           /* 0xD68 */
    s16 cmdTarget;      /* 0xD6A */
    Vec3 cmdGoal;       /* 0xD6C */
    u8 flagLatched;     /* 0xD78 */
    u8 cmdSub;          /* 0xD79 */
    u8 cmdLatch;        /* 0xD7A */
    u8 scriptSeq;       /* 0xD7B */
} ZombieStreamView;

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
extern f32 D_00239E18;
extern u8 D_0023BF7C;
extern ZombieShortVec *D_006E4E60[];
extern Vec3 D_006E5548;
extern f32 D_006F4DC0[][3];
extern u32 D_0048AD90[];
extern s16 D_006E5650[];
extern EnemySet D_0071A030[];
extern EnemySetWaitRow D_0071A06E[];

void activate_actor_animation_track_banks(DrawObjFull *o);
/* match: empty parameter list passes u8 link without pointer cast disagreement. */
void advance_actor_route_and_publish_randomized_interaction_transition_candidate();
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
/* match: empty parameter list preserves C89 s16 sign-extension while agreeing with geom.c. */
f32 func_003400C0();
f32 func_00340100();
f32 func_00341860(f32 x);
s16 func_00346C50(const f32 *from, const f32 *to);
void func_006651B0(Thing *t);
void func_006782F0(WaitThing *t);
void func_00678E60(Thing *t, s32 motion, s8 start);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 a);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);
/* match: empty parameter list preserves C89 s16 sign-extension while agreeing with collision.c. */
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate();
u16 random_number(s32 n);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
s32 resolve_interaction_pose_through_two_id_banks_candidate(u8 id, Character *t, f32 *pos, s32 *yaw, s32 mode);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void sample_two_actor_joint_surface_heights_and_approach_incline_angles_candidate();
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
    Thing *t, s32 act, s32 step);
s32 select_actor_height_and_related_flag_action_transition_candidate(Enemy *t);
void select_actor_substate(Thing *t);
s32 test_actor_nonpositive_health_and_roster_status_one_candidate(Thing *t);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
void Thing_RotateVector(Thing *t, f32 *in, f32 *out);
s32 Thing_TakeCandidateTarget(Thing *t);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 step);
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
void func_00679370(Thing *t, s32 motion, s8 start);
void reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(Thing *t);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);

void Zombie_ChooseBaseAction(Thing *t);
void Zombie_TickScriptWait(Thing *t);
void Zombie_WaitInitialIncline(Thing *t);

#endif
