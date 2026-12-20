/* FILE 1 ONLY | game > enemies > giant spider > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "giant_spider_steps.h"

/* Actions. */
EnemyStep D_006FD0C0[5] = {
    initialize_actor_6cf0c0_alignment_material_and_status_candidate,
    GiantSpider_Move,
    GiantSpider_Attack,
    GiantSpider_Hurt,
    GiantSpider_Down,
};

/* Moving on a surface. */
EnemyStep D_006FD0E0[9] = {
    GiantSpider_IdleStep,
    GiantSpider_WalkAboutStep,
    GiantSpider_TurnInPlaceStep,
    GiantSpider_StandStep,
    GiantSpider_ChaseStep,
    GiantSpider_TurnToTargetStep,
    GiantSpider_DropToFloor,
    GiantSpider_TurnOntoSurface,
    GiantSpider_SlideBackStep,
};

/* Attacking. */
EnemyStep jtbl_006FD110[4] = {
    GiantSpider_SpitStep,
    GiantSpider_LeapAtTargetStep,
    GiantSpider_SpitSlowStep,
    GiantSpider_BiteStep,
};

/* Falling and getting up. */
EnemyStep jtbl_006FD130[6] = {
    GiantSpider_FallDownStep,
    GiantSpider_GetUpStep,
    GiantSpider_DieStep,
    GiantSpider_StaggerStep,
    GiantSpider_GetUpOtherSideStep,
    GiantSpider_DieOtherSideStep,
};

/* Hurt. */
EnemyStep jtbl_006FD120[3] = {
    GiantSpider_Flinch,
    GiantSpider_JumpOffSurfaceStep,
    GiantSpider_Drop,
};
