#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > type_45_steps.h */
#ifndef TYPE_45_STEPS_H
#define TYPE_45_STEPS_H

/* The type 45 actions and the steps they dispatch. */
#include "enemy_step.h"
#include "actor_d_step.h"
#include "actor_f2.h"

/* Actions. */
void Enemy45_Start();
void Enemy45_Move(Thing *t);
void dispatch_step_5E5ED0(ActorD *a);
void dispatch_step_5E6640(ActorD *a);
void dispatch_step_5E68A0(ActorD *a);
void Zombie_RunSpecialStep(Thing *t);
void dispatch_step_5E7790(ActorD *a);
void dispatch_step_5E8AB0(ActorD *a);

/* Movement. */
void Enemy45_Idle(ActorD *a);
void Enemy45_WalkRoute(ActorD *a);
void Enemy45_StandAndWatch(ActorD *a);
void Enemy45_WalkAfterTarget(ActorD *a);
void Enemy45_HurryAfterTarget(ActorD *a);
void Enemy45_StepWalkToDoor();
void Enemy45_StepGoToTargetNode();
void Enemy45_WalkAfterTargetBriefly(ActorD *a);
void glide_actor_to_stored_point(ActorD *a);

/* Attacking. */
void turn_to_target_then_play_motion(ActorD *a);
void Enemy45_AttackFirst(ActorD *a);
void Zombie_PlayHalfTurn(Thing *t);
void Zombie_PlayShortMotion7(Thing *t);
void Enemy45_AttackSecond(ActorD *a);
void Enemy45_StepAttackFromAhead();

/* After a hit. */
void Zombie_TurnAndRecoil(ActorD *a);
void Enemy45_Hurt(Thing *t);
void Enemy45_HurtSecondSlot(Thing *t);

/* Down. */
void Enemy45_StepWalkToSpot();
void Zombie_RunUnhittablePhase(Thing *t);
void Enemy45_StepWalkUpToDoor();
void Enemy45_StepLieAtSpot();
void Enemy45_StepComeBack();
void Enemy45_StayDownHidden(ActorF2 *a);

/* Hidden. */
void Enemy45_StayHidden(ActorF2 *a);
void Zombie_WaitToComeOutOfDoor(ActorD *a);
void Zombie_WaitThenAppearB(ActorD *a);

/* Entering a room. */
void dispatch_step_5E77B0(ActorD *a);
void Enemy45_GoThroughDoor();
void Enemy45_ComeThroughDoor();
void Enemy45_ComeOutOfDoor(ActorD *a);

/* Returning to the room. */
void Zombie_ReturnThroughDoor(ActorD *a);
void Enemy45_ReturnWalking(Thing *t);
void Zombie_AppearAndRoute(Thing *t);

/* Door sequence while down. */
void advance_substep_and_start_tracks(ActorD *a);
void Enemy45_TurnToDoor(Thing *t);
void Enemy45_StepAtDoor();
void Enemy45_OpenDoorStart(Thing *t);
void Zombie_DownedWait(ActorD *a);
void Enemy45_DoorWaitStart(Thing *t);
void Zombie_WaitForDoor(Thing *t);
void Zombie_StartDoorScript(Thing *t);
void Zombie_CountdownToPhase3(Thing *t);
void func_005E7E20(Thing *t);
void Enemy45_DoorRecheck(Thing *t);
void Enemy45_WalkToDoorStart(Thing *t);
void Enemy45_WalkToDoor(ActorD *a);

/* Door sequence on entry. */
void Enemy45_LeaveByDoor(ActorF2 *t);
/* What the type-45 steps call. */
void Enemy45_GoWatchTarget(Thing *t);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
extern f32 gEnemySpeeds[][3];

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > type_45_steps.h */
#ifndef TYPE_45_STEPS_H
#define TYPE_45_STEPS_H

/* The type 45 actions and the steps they dispatch. */
#include "enemy_step.h"
#include "actor_d_step.h"
#include "actor_f2.h"

/* Actions. */
void Enemy45_Start();
void Enemy45_Move(Thing *t);
void dispatch_step_5E5ED0(ActorD *a);
void dispatch_step_5E6640(ActorD *a);
void dispatch_step_5E68A0(ActorD *a);
void Zombie_RunSpecialStep(Thing *t);
void dispatch_step_5E7790(ActorD *a);
void dispatch_step_5E8AB0(ActorD *a);

/* Movement. */
void Enemy45_Idle(ActorD *a);
void Enemy45_WalkRoute(ActorD *a);
void Enemy45_StandAndWatch(ActorD *a);
void Enemy45_WalkAfterTarget(ActorD *a);
void Enemy45_HurryAfterTarget(ActorD *a);
void Enemy45_StepWalkToDoor();
void Enemy45_StepGoToTargetNode();
void Enemy45_WalkAfterTargetBriefly(ActorD *a);
void glide_actor_to_stored_point(ActorD *a);

/* Attacking. */
void turn_to_target_then_play_motion(ActorD *a);
void Enemy45_AttackFirst(ActorD *a);
void func_005E6180(Thing *t);
void func_005E6280(Thing *t);
void Enemy45_AttackSecond(ActorD *a);
void Enemy45_StepAttackFromAhead();

/* After a hit. */
void bind_target_and_play_motion(ActorD *a);
void Enemy45_Hurt(Thing *t);
void Enemy45_HurtSecondSlot(Thing *t);

/* Down. */
void func_005E68C0(ActorD *a);
void func_005E6C50(Thing *t);
void Enemy45_StepWalkUpToDoor();
void Enemy45_StepLieAtSpot();
void Enemy45_StepComeBack();
void Enemy45_StayDownHidden(ActorF2 *a);

/* Hidden. */
void Enemy45_StayHidden(ActorF2 *a);
void update_item_wait_state(ActorD *a);
void update_item_wait_state_b(ActorD *a);

/* Entering a room. */
void dispatch_step_5E77B0(ActorD *a);
void Enemy45_GoThroughDoor();
void Enemy45_ComeThroughDoor();
void Enemy45_ComeOutOfDoor(ActorD *a);

/* Returning to the room. */
void enter_route_node_state_from_slot(ActorD *a);
void Enemy45_ReturnWalking(Thing *t);
void func_005E8CB0(Thing *t);

/* Door sequence while down. */
void advance_substep_and_start_tracks(ActorD *a);
void Enemy45_TurnToDoor(Thing *t);
void Enemy45_StepAtDoor();
void Enemy45_OpenDoorStart(Thing *t);
void func_005E6CB0(ActorD *a);
void Enemy45_DoorWaitStart(Thing *t);
void func_005E7CA0(Thing *t);
void func_005E7D40(Thing *t);
void func_005E7DB0(Thing *t);
void func_005E7E20(Thing *t);
void Enemy45_DoorRecheck(Thing *t);
void Enemy45_WalkToDoorStart(Thing *t);
void Enemy45_WalkToDoor(ActorD *a);

/* Door sequence on entry. */
void Enemy45_LeaveByDoor(ActorF2 *t);
/* What the type-45 steps call. */
void Enemy45_GoWatchTarget(Thing *t);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
extern f32 gEnemySpeeds[][3];

#endif

#else
#ifndef TYPE_45_STEPS_H
#define TYPE_45_STEPS_H

/* The type 45 actions and the steps they dispatch. */
#include "enemy_step.h"
#include "actor_d_step.h"
#include "actor_f2.h"

/* Actions. */
void func_005E4D50(Thing *t);
void Enemy45_Move(Thing *t);
void dispatch_step_5E5ED0(ActorD *a);
void dispatch_step_5E6640(ActorD *a);
void dispatch_step_5E68A0(ActorD *a);
void Zombie_RunSpecialStep(Thing *t);
void dispatch_step_5E7790(ActorD *a);
void dispatch_step_5E8AB0(ActorD *a);

/* Movement. */
void Enemy45_Idle(ActorD *a);
void Enemy45_WalkRoute(ActorD *a);
void Enemy45_StandAndWatch(ActorD *a);
void Enemy45_WalkAfterTarget(ActorD *a);
void Enemy45_HurryAfterTarget(ActorD *a);
void func_005E57A0(Thing *t);
void func_005E5A30(Thing *t);
void Enemy45_WalkAfterTargetBriefly(ActorD *a);
void glide_actor_to_stored_point(ActorD *a);

/* Attacking. */
void turn_to_target_then_play_motion(ActorD *a);
void Enemy45_AttackFirst(ActorD *a);
void func_005E6180(Thing *t);
void func_005E6280(Thing *t);
void Enemy45_AttackSecond(ActorD *a);
void func_005E6450(ActorD *a);

/* After a hit. */
void bind_target_and_play_motion(ActorD *a);
void Enemy45_Hurt(Thing *t);
void Enemy45_HurtSecondSlot(Thing *t);

/* Down. */
void func_005E68C0(ActorD *a);
void func_005E6C50(Thing *t);
void func_005E6D50(ActorD *a);
void func_005E7090(ActorD *a);
void f2_func_005E7280(ActorD *a);
void Enemy45_StayDownHidden(ActorF2 *a);

/* Hidden. */
void Enemy45_StayHidden(ActorF2 *a);
void update_item_wait_state(ActorD *a);
void update_item_wait_state_b(ActorD *a);

/* Entering a room. */
void dispatch_step_5E77B0(ActorD *a);
void func_005E8020(ActorD *a);
void func_005E8310(ActorD *a);
void Enemy45_ComeOutOfDoor(ActorD *a);

/* Returning to the room. */
void enter_route_node_state_from_slot(ActorD *a);
void Enemy45_ReturnWalking(Thing *t);
void func_005E8CB0(Thing *t);

/* Door sequence while down. */
void advance_substep_and_start_tracks(ActorD *a);
void Enemy45_TurnToDoor(Thing *t);
void func_005E78B0(ActorD *a);
void Enemy45_OpenDoorStart(Thing *t);
void func_005E6CB0(ActorD *a);
void Enemy45_DoorWaitStart(Thing *t);
void func_005E7CA0(Thing *t);
void func_005E7D40(Thing *t);
void func_005E7DB0(Thing *t);
void func_005E7E20(Thing *t);
void Enemy45_DoorRecheck(Thing *t);
void Enemy45_WalkToDoorStart(Thing *t);
void Enemy45_WalkToDoor(ActorD *a);

/* Door sequence on entry. */
void Enemy45_LeaveByDoor(ActorF2 *t);
#endif

#endif
