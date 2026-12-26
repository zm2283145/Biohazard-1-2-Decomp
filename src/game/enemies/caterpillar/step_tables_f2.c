/* FILE 2 ONLY | game > enemies > caterpillar > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "caterpillar_steps.h"

/* Actions. */
void Caterpillar_CrawlAlongRoute(Enemy *t);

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

/* Movement. */
EnemyStep jtbl_0073C600[9] = {
    Caterpillar_CrawlAlongRoute,
    func_00699BD0,
    Caterpillar_ChaseTarget,
    (EnemyStep)Caterpillar_ClimbAway,
    (EnemyStep)Caterpillar_ClimbAway,
    func_0069B1C0,
    func_0069B530,
    (EnemyStep)Caterpillar_WaitThenRaise,
    Caterpillar_CrawlFarAlongRoute,
};

/* Attacks. */
EnemyStep jtbl_0073C630[9] = {
    (EnemyStep)Caterpillar_AttackSingle,
    (EnemyStep)Caterpillar_AttackSingle,
    func_0069D0D0,
    func_0069D500,
    (EnemyStep)Caterpillar_LungeAttack,
    (EnemyStep)Caterpillar_AttackDouble,
    (EnemyStep)Caterpillar_AttackDouble,
    func_0069CDF0,
    func_0069CDF0,
};

/* After a hit. */
EnemyStep jtbl_0073C660[5] = {
    (EnemyStep)Caterpillar_NoHurtStep,
    (EnemyStep)Caterpillar_ReactToHit,
    (EnemyStep)Caterpillar_ReactToHit,
    (EnemyStep)Caterpillar_KnockedDown,
    func_0069DD90,
};
