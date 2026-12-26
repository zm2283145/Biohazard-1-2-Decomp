/* FILE 2 ONLY | game > enemies > crow > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "crow_steps.h"

/* Actions. */
EnemyStep D_0071A160[11] = {
    func_005B5900,
    Enemy_StepWithInterest10,
    Crow_AttackF2,
    Crow_RunHurtAction,
    Crow_Down,
    Crow_Waiting,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)Enemy_PlayLoopingMotion,
    func_005B96A0,
};

/* Moving and attacking. */
EnemyStep D_0071A190[14] = {
    Crow_MoveStep0F2,
    Crow_MoveStep1F2,
    Crow_MoveStep2F2,
    (EnemyStep)Crow_MoveStep3F2,
    (EnemyStep)Crow_MoveStep4F2,
    Crow_IdlePeckOrLook,
    Crow_MoveStep6F2,
    Crow_TakeOffStepF2,
    func_005B66F0,
    Crow_DescendAndLand,
    Crow_ClimbAwayStepF2,
    Crow_DropAndTakeOff,
    func_005B71A0,
    Crow_GlideToSentPose,
};

/* Attacking. */
EnemyStep D_0071A1C8[3] = {
    Crow_AttackStep0,
    Crow_AttackStep1,
    Crow_PeckGrabbedPlayer,
};
