/* FILE 2 ONLY | game > enemies > caterpillar > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "caterpillar_steps.h"

EnemyStep D_0073C5D0[9] = {
    Caterpillar_Enter,
    Caterpillar_RunMoveActionF2,
    Caterpillar_Attack,
    Caterpillar_RunHurtAction,
    (EnemyStep)Caterpillar_Die,
    func_0069C690,
    Caterpillar_RunAction6,
    (EnemyStep)Caterpillar_GlideToSentPose,
    (EnemyStep)Caterpillar_Hide,
};
