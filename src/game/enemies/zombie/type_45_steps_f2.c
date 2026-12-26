/* FILE 2 ONLY | game > enemies > zombie > type_45_steps_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "type_45_steps.h"

/* Actions. */
void Enemy45_StepComeBack(ActorD *t);

EnemyStep D_0071CC50[12] = {
    func_005E4D50,
    Enemy45_Move,
    (EnemyStep)dispatch_step_5E5ED0,
    (EnemyStep)dispatch_step_5E6640,
    (EnemyStep)dispatch_step_5E68A0,
    Zombie_RunSpecialStep,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)dispatch_step_5E7790,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)dispatch_step_5E8AB0,
    (EnemyStep)Enemy_PlayLoopingMotion,
};

/* Movement. */
EnemyStep D_0071CC80[9] = {
    (EnemyStep)Enemy45_Idle,
    (EnemyStep)Enemy45_WalkRoute,
    (EnemyStep)Enemy45_StandAndWatch,
    (EnemyStep)Enemy45_WalkAfterTarget,
    (EnemyStep)Enemy45_HurryAfterTarget,
    func_005E57A0,
    func_005E5A30,
    (EnemyStep)Enemy45_WalkAfterTargetBriefly,
    (EnemyStep)glide_actor_to_stored_point,
};

/* Attacking. */
ActorDStep jtbl_0071CCB0[6] = {
    turn_to_target_then_play_motion,
    Enemy45_AttackFirst,
    (ActorDStep)func_005E6180,
    (ActorDStep)func_005E6280,
    Enemy45_AttackSecond,
    func_005E6450,
};

/* After a hit. */
ActorDStep jtbl_0071CCC8[3] = {
    bind_target_and_play_motion,
    (ActorDStep)Enemy45_Hurt,
    (ActorDStep)Enemy45_HurtSecondSlot,
};

/* Down. */
ActorDStep jtbl_0071CCE0[6] = {
    func_005E68C0,
    (ActorDStep)func_005E6C50,
    func_005E6D50,
    func_005E7090,
    Enemy45_StepComeBack,
    (ActorDStep)Enemy45_StayDownHidden,
};

/* Hidden. */
EnemyStep D_006E4B60[4] = {
    (EnemyStep)Enemy45_StayHidden,
    (EnemyStep)Enemy45_StayHidden,
    (EnemyStep)update_item_wait_state,
    (EnemyStep)update_item_wait_state_b,
};

/* Entering a room. */
ActorDStep jtbl_0071CD10[4] = {
    dispatch_step_5E77B0,
    func_005E8020,
    func_005E8310,
    Enemy45_ComeOutOfDoor,
};

/* Returning to the room. */
ActorDStep jtbl_0071CD20[3] = {
    enter_route_node_state_from_slot,
    (ActorDStep)Enemy45_ReturnWalking,
    (ActorDStep)func_005E8CB0,
};

/* Door sequence while down. */
EnemyStep D_0071CDE0[13] = {
    (EnemyStep)advance_substep_and_start_tracks,
    Enemy45_TurnToDoor,
    (EnemyStep)func_005E78B0,
    Enemy45_OpenDoorStart,
    (EnemyStep)func_005E6CB0,
    Enemy45_DoorWaitStart,
    func_005E7CA0,
    func_005E7D40,
    func_005E7DB0,
    func_005E7E20,
    Enemy45_DoorRecheck,
    Enemy45_WalkToDoorStart,
    (EnemyStep)Enemy45_WalkToDoor,
};

/* Door sequence on entry. */
ActorDStep jtbl_0071CE20[13] = {
    advance_substep_and_start_tracks,
    (ActorDStep)Enemy45_TurnToDoor,
    func_005E78B0,
    (ActorDStep)Enemy45_OpenDoorStart,
    (ActorDStep)Enemy45_LeaveByDoor,
    (ActorDStep)Enemy45_DoorWaitStart,
    (ActorDStep)func_005E7CA0,
    (ActorDStep)func_005E7D40,
    (ActorDStep)func_005E7DB0,
    (ActorDStep)func_005E7E20,
    (ActorDStep)Enemy45_DoorRecheck,
    (ActorDStep)Enemy45_WalkToDoorStart,
    Enemy45_WalkToDoor,
};
