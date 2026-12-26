#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > scissortail_steps.h */
#ifndef SCISSORTAIL_STEPS_H
#define SCISSORTAIL_STEPS_H

/* The scissortail actions and the steps they dispatch. */
#include "enemy_step.h"
#include "scissortail.h"
#ifdef VERSION_F2
#include "actor_f2.h"
#include "actor_d_step.h"
#endif

/* Actions. */
void dispatch_actor_secondary_table712550_and_run_internal_motion12_descriptor17_callback(Thing *t);

/* Movement. */
void tick_motion_hold_reselect(Thing *t);
void tick_variant_motion_hold(DrawObjFull *o);
void tick_motion_turn_10(Thing *t);

/* After a hit. */
void play_reaction_motion20_until_completion_then_select_health_dependent_recovery(DrawObjFull *o);

#ifdef VERSION_F1

/* Actions. */
void Scissortail_Init(Thing *t);
void Scissortail_RunMoveAction(Thing *t);
void Scissortail_RunHurtAction(Thing *t);
void Scissortail_RunDownAction(Thing *t);
void Scissortail_RunReturnAction(Thing *t);

/* Movement. */
void Scissortail_PlayMotionLoops(Thing *t);
void Scissortail_PlayMotion7ThenIdle(Thing *t);
void Scissortail_TurnInPlace(Thing *t);
void chase_target_using_motion8_route_goal(Thing *o);
void chase_target_using_motion9_route_goal(Thing *o);
void retreat_with_motion8_opposite_target(Thing *o);
void retreat_with_motion9_opposite_target(Thing *o);
void Scissortail_GoIntoHiding(Thing *t);
void Scissortail_ComeOutOfHiding(Thing *t);
void Scissortail_SnapToSurfaceAndPlayMotion8(Thing *t);
void Scissortail_GlideToSentPose(Thing *t);

/* Attacks. */
void play_target_motion_then_respond(Thing *t);
void func_00626050(Thing *t);
void Scissortail_LeapDownAttack(Thing *t);
void Scissortail_GrabTarget(Thing *t);

/* After a hit. */
void Scissortail_Flinch(Thing *t);
void play_reaction_then_enter_action_4(DrawObjFull *o);

/* Recovery. */
void Scissortail_LandAfterFall(Thing *t);
void Scissortail_GetUp(Thing *t);
void Scissortail_FallDead(Thing *t);
void Scissortail_LieUntilRespawn(Thing *t);
void Scissortail_FadeOut(Thing *t);

/* Returning to a surface. */
void Scissortail_WaitToPounce(Thing *t);
void Scissortail_AppearWhenTargeted(Thing *t);
void Scissortail_GetUpWhenTargeted(Thing *t);
void Scissortail_RiseWhenTargeted(Thing *t);
void Scissortail_WaitHiddenThenHold(Thing *t);
void Scissortail_Respawn(Thing *t);
void Scissortail_WakeUp(DrawObjFull *o);
#else

/* Actions. */
void func_00629DC0(Thing *t);
void func_0062A270(Thing *t);
void dispatch_step_62C6B0(ActorD *a);
void dispatch_step_62CF20(ActorD *a);
void dispatch_step_62D530(ActorD *a);

/* Movement. */
void func_0062A330(Thing *t);
void func_0062A430(Thing *t);
void Scissortail_WalkRoute(Thing *t);
void func_0062A6D0(ActorD *a);
void Enemy_FlyChaseA(Thing *t);
void Enemy_FlyChaseB(Thing *t);
void Scissortail_StepCallOut();
void Scissortail_StepComeOut();
void Enemy_SlideToSavedPos(ActorF2 *o);

/* Attacks. */
void play_target_motion_then_respond(ActorD *a);
void func_0062B8A0(Thing *t);
void Scissortail_LeapDownAttack(Thing *t);
void Scissortail_GrabTarget(Thing *t);

/* After a hit. */
void play_category_motion_then_follow_up(ActorD *a);
void play_reaction_then_enter_action_4(ActorD *a);
#endif

#endif

#else
#ifndef SCISSORTAIL_STEPS_H
#define SCISSORTAIL_STEPS_H

/* The scissortail actions and the steps they dispatch. */
#include "enemy_step.h"
#include "scissortail.h"
#ifdef VERSION_F2
#include "actor_f2.h"
#include "actor_d_step.h"
#endif

/* Actions. */
void dispatch_actor_secondary_table712550_and_run_internal_motion12_descriptor17_callback(Thing *t);

/* Movement. */
void tick_motion_hold_reselect(Thing *t);
void tick_variant_motion_hold(DrawObjFull *o);
void tick_motion_turn_10(Thing *t);

/* After a hit. */
void play_reaction_motion20_until_completion_then_select_health_dependent_recovery(DrawObjFull *o);

#ifdef VERSION_F1

/* Actions. */
/* match: empty parameter list lets Scissortail_Init take ScissortailSurfaceView * without a cast CSE. */
void Scissortail_Init();
void dispatch_actor_655d40_substates(Thing *t);
void mark_actor_record_status_bit10_dispatch_reaction_table_and_run_internal_variant_motion(Thing *t);
void dispatch_recovery_table712580_and_run_internal_motion25_hold_or_completion_path(Thing *t);
void dispatch_surface_reentry_table7125a0_and_run_internal_motion29_attachment_sequence(Thing *t);

/* Movement. */
void tick_motion_variant_loop(Thing *t);
void run_actor_motion7(Thing *t);
void tick_timed_turn(Thing *t);
void chase_target_using_motion8_route_goal(Thing *o);
void chase_target_using_motion9_route_goal(Thing *o);
void retreat_with_motion8_opposite_target(Thing *o);
void retreat_with_motion9_opposite_target(Thing *o);
void tick_motion_2f(Thing *t);
void tick_motion_2e(Thing *t);
void initialize_surface_alignment_from_cardinal_probe_then_run_timed_motion8_and_reselect_target(Thing *t);
void interpolate_actor_to_received_pose_over_twenty_updates_then_restore_saved_state_tuple(Thing *t);

/* Attacks. */
void play_target_motion_then_respond(Thing *t);
void Scissortail_LeapAttack(Thing *t);
void Scissortail_LeapDownAttack(Thing *t);
void Scissortail_GrabTarget(Thing *t);

/* After a hit. */
void Scissortail_Flinch(Thing *t);
void play_reaction_then_enter_action_4(DrawObjFull *o);

/* Recovery. */
void tick_motion_25(Thing *t);
void tick_motion_28(Thing *t);
void tick_motion_26(Thing *t);
void tick_motion_27(Thing *t);
void fade_actor_out_with_sound(Thing *t);

/* Returning to a surface. */
void func_00627B10(Thing *t);
void tick_motion_2a(Thing *t);
void tick_motion_2b(Thing *t);
void tick_motion_2d(Thing *t);
void tick_motion_08(Thing *t);
void relocate_actor_to_room_slot(Thing *t);
void tick_motion_08_short(DrawObjFull *o);
#else

/* Actions. */
void func_00629DC0(Thing *t);
void func_0062A270(Thing *t);
void dispatch_step_62C6B0(ActorD *a);
void dispatch_step_62CF20(ActorD *a);
void dispatch_step_62D530(ActorD *a);

/* Movement. */
void func_0062A330(Thing *t);
void func_0062A430(Thing *t);
void Scissortail_WalkRoute(Thing *t);
void func_0062A6D0(ActorD *a);
void func_0062AAB0(Thing *t);
void func_0062AC70(Thing *t);
void func_0062AF50(Thing *t);
void func_0062B160(Thing *t);
void func_0062B5F0(ActorF2 *o);

/* Attacks. */
void play_target_motion_then_respond(ActorD *a);
void func_0062B8A0(Thing *t);
void Scissortail_LeapDownAttack(Thing *t);
void Scissortail_GrabTarget(Thing *t);

/* After a hit. */
void play_category_motion_then_follow_up(ActorD *a);
void play_reaction_then_enter_action_4(ActorD *a);
#endif

#endif

#endif
