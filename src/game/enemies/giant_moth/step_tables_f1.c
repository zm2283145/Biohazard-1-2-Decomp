/* FILE 1 ONLY | game > enemies > giant moth > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "giant_moth_steps.h"

/* Actions. */
EnemyStep D_006D8B60[5] = {
    Moth_Init,
    Moth_Move,
    Moth_Attack,
    Moth_Hurt,
    Moth_Gone,
};

/* Movement. */
EnemyStep D_006D8B80[5] = {
    Moth_Idle,
    Moth_LeaveWall,
    Moth_FlyAndPerch,
    Moth_SwoopAcrossPit,
    Moth_GlideToSentPose,
};

/* After a hit. */
EnemyStep jtbl_006D8C20[8] = {
    Moth_HurtOnWall,
    Moth_KnockedOffWall,
    Moth_KnockedOffWallFast,
    Moth_HurtInAir,
    Moth_HurtInAir2,
    Moth_HurtInAir3,
    Moth_DieInAir,
    Moth_DieOnWall,
};
