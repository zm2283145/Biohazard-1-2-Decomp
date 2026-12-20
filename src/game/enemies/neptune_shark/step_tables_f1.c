/* FILE 1 ONLY | game > enemies > neptune shark > step_tables_f1.c */
/* Neptune_Update selects one of two identical action tables using unk4. */
#include "neptune_shark_steps.h"

/* Actions when unk4 is set. */
EnemyStep D_006FC480[6] = {
    Neptune_Init,
    Neptune_Move,
    Neptune_Attack,
    Neptune_Hurt,
    Neptune_DieAndFloat,
    Neptune_RunChaseAction,
};

/* Actions when unk4 is clear. */
EnemyStep D_006FC4A0[6] = {
    Neptune_Init,
    Neptune_Move,
    Neptune_Attack,
    Neptune_Hurt,
    Neptune_DieAndFloat,
    Neptune_RunChaseAction,
};

/* Movement. */
EnemyStep jtbl_006FC4C0[4] = {
    Neptune_WaitForPlayerStep,
    func_0069A8C0,
    func_0069A8C0,
    func_0069A8C0,
};
