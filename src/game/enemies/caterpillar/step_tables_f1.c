/* FILE 1 ONLY | game > enemies > caterpillar > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "caterpillar_steps.h"

/* Actions. */
EnemyStep D_006D7470[8] = {
    Caterpillar_Init,
    Caterpillar_RunMoveAction,
    Caterpillar_SpitShot,
    Caterpillar_FlinchBack,
    Caterpillar_DieAndShrink,
    Caterpillar_RunCrawlAction,
    Caterpillar_WaitAndDropIn,
    Caterpillar_GlideToSentPose,
};

/* Movement. */
EnemyStep D_006D7490[4] = {
    Caterpillar_IdleStep,
    Caterpillar_PlayMotionChain,
    Caterpillar_CrawlAlongRoute,
    Caterpillar_WaitCrawlAndRest,
};
