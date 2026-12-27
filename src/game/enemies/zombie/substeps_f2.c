/* FILE 2 ONLY | game > enemies > zombie > substeps_f2.c */
#include "common.h"
/* Each action uses its own list of steps. The final three tables pick
   the next action by zombie kind instead of by step number. */
#include "zombie_substeps_f2.h"

/* Movement and route following. */

/* Zombie_Idle */
void Zombie_LieDowned(Enemy *t);

ZombieStep jtbl_00726850[3] = {
    func_006757F0,
    Zombie_IdleLoop,
    Zombie_WaitThenReact,
};

/* Zombie_Chase */
ZombieStep jtbl_007268B0[3] = {
    (ZombieStep)Zombie_ChaseStart,
    (ZombieStep)Zombie_ChaseSetOff,
    (ZombieStep)Zombie_ChaseLoop,
};

/* Zombie_ChaseNearHome */
ZombieStep jtbl_00726A00[3] = {
    (ZombieStep)Zombie_ChaseDirectStart,
    Zombie_ChaseDirectLoop,
    Zombie_ChaseInHomeCircle,
};

/* Zombie_Move */
ZombieActorStep D_00726820[11] = {
    (ZombieActorStep)Zombie_RunMoveStep,
    (ZombieActorStep)Zombie_RunMoveStep,
    (ZombieActorStep)Zombie_RunMoveStep,
    (ZombieActorStep)Zombie_MoveStepOffFloor,
    (ZombieActorStep)Zombie_MoveStepOffFloor,
    (ZombieActorStep)Zombie_RunMoveStep,
    (ZombieActorStep)Zombie_RunMoveStep,
    (ZombieActorStep)Zombie_MoveKind7,
    (ZombieActorStep)Zombie_RunMoveStep,
    (ZombieActorStep)Zombie_RunMoveStep,
    (ZombieActorStep)Zombie_RunMoveStep,
};

/* Zombie_Patrol */
ZombieStep jtbl_00726940[4] = {
    (ZombieStep)Zombie_PatrolStart,
    (ZombieStep)Zombie_PatrolSetOff,
    (ZombieStep)Zombie_PatrolLoop,
    (ZombieStep)Zombie_PatrolFinish,
};

/* Grabs and turning attacks. */

/* Zombie_RunGrab */
ZombieActorStep D_00726600[13] = {
    (ZombieActorStep)Enemy_RunStepWhileTargetInMotionB0,
    (ZombieActorStep)Zombie_SecondGrab,
    (ZombieActorStep)Zombie_ThirdGrab,
    (ZombieActorStep)Zombie_TurnGrab,
    (ZombieActorStep)Zombie_NoLungeStep,
    (ZombieActorStep)Zombie_ReachGrab,
    (ZombieActorStep)Zombie_HalfTurnGrab,
    (ZombieActorStep)func_0067B130,
    Zombie_PlacedGrab,
    (ZombieActorStep)Zombie_TurnAttack,
    (ZombieActorStep)Zombie_Drop,
    (ZombieActorStep)Zombie_Swipe,
    f2_func_0067C1A0,
};

/* Zombie_SecondGrab */
ZombieStep D_00726AB0[8] = {
    (ZombieStep)Zombie_SecondGrabStart,
    (ZombieStep)Zombie_SecondGrabConnect,
    (ZombieStep)Zombie_SecondGrabPullIn,
    (ZombieStep)Zombie_SecondGrabHold,
    func_0067A200,
    (ZombieStep)func_0067A270,
    (ZombieStep)Zombie_SecondGrabRelease,
    func_0067A520,
};

/* Zombie_ThirdGrab */
ZombieStep D_00726AF0[6] = {
    (ZombieStep)Zombie_ThirdGrabStart,
    (ZombieStep)Zombie_ThirdGrabConnect,
    func_0067A8F0,
    Zombie_WaitWhileHolding,
    Zombie_ThirdGrabRelease,
    Zombie_ThirdGrabRelease,
};

/* Zombie_PlacedGrab */
ZombieActorStep D_00726B80[6] = {
    Zombie_PlacedGrabStart,
    Zombie_PlacedGrabWait,
    (ZombieActorStep)Zombie_PlacedGrabHold,
    (ZombieActorStep)Zombie_HoldAtPlace,
    func_0067BB30,
    func_0067BBD0,
};

/* Zombie_TurnAttack */
ZombieStep jtbl_00726BB0[5] = {
    Zombie_TurnAttackStart,
    Zombie_TurnAttackHalfTurn,
    Zombie_TurnAttackSettle,
    Zombie_TurnAttackFace,
    Zombie_TurnAttackEnd,
};

/* Taking damage, getting up and waiting. */

/* Zombie_Downed */
ZombieStep jtbl_00726670[13] = {
    Zombie_LieDowned,
    Zombie_GetUpPoseA,
    func_0067D4E0,
    f2_func_0067D8B0,
    Zombie_GetUpPoseB,
    Zombie_GetUpPoseC,
    Zombie_GetUpPoseD,
    (ZombieStep)Zombie_RespawnAtRandomSpot,
    Zombie_Reappear,
    Zombie_FadeOutBody,
    Zombie_RunWaitStepA,
    Zombie_RunWaitStepB,
    func_0067E430,
};

/* Opening doors, crossing and coming back into the room. */

/* Zombie_ReturnToRoom */
ZombieStep jtbl_007267A0[5] = {
    (ZombieStep)Zombie_ReturnToRoomStart,
    (ZombieStep)func_00684680,
    (ZombieStep)func_006847D0,
    (ZombieStep)Zombie_ReturnWalking,
    (ZombieStep)Zombie_ReturnSlowWalk,
};

/* Zombie_OpenDoor */
ZombieStep jtbl_00726CE0[4] = {
    Zombie_OpenDoorStart,
    Zombie_TurnToDoorFacing,
    (ZombieStep)Zombie_OpenDoorWait,
    (ZombieStep)Zombie_OpenDoorLeave,
};

/* Zombie_ComeInByDoor */
ZombieStep jtbl_00726D30[13] = {
    func_00683880,
    (ZombieStep)Zombie_DoorWalkStart,
    Zombie_WaitThenFollowRoute,
    Zombie_DoorStandStart,
    Zombie_EntryDoorCheck,
    func_00683DB0,
    func_00683E10,
    func_00683E60,
    Zombie_StartTimedMotion,
    Zombie_WaitInDoorway,
    func_00684070,
    (ZombieStep)func_00684150,
    func_00684220,
};

/* Choosing the next action by zombie kind. */

/* Zombie_StartWander */
ZombieStep D_00726DD0[11] = {
    func_006852F0,
    func_006852F0,
    func_006852F0,
    (ZombieStep)Zombie_ChooseFollowRoute,
    Zombie_ChooseChase,
    func_006852F0,
    Zombie_ChooseActionKind6,
    Zombie_ChooseHomeAction,
    func_006852F0,
    (ZombieStep)Zombie_ChooseReachStep,
    func_006852F0,
};

/* Enemy_EndAction */
ZombieStep D_00726E00[11] = {
    func_006852F0,
    func_006852F0,
    func_006852F0,
    (ZombieStep)Zombie_ChooseFollowRoute,
    (ZombieStep)Zombie_ChooseReactStep,
    func_006852F0,
    Zombie_ChooseActionKind6,
    Zombie_ChooseHomeAction,
    func_006852F0,
    (ZombieStep)Zombie_ChooseReachStep,
    func_006852F0,
};
