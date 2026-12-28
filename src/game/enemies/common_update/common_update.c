// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > enemies > common update > common_update.c */
/* What every enemy shares: holding on to a target, the knock-down counter, moving by a motion's step, unpacking
 * messages from other machines, and the per-type handler tables.
 *
 * Taking a new target when hit, adding to the knock-down counter and counting it down, and the unpacking of the
 * interest rows are the first functions. Each enemy type has a check and a start function for sliding to a
 * saved pose. File 1 also dispatches door actions, hit reactions and action flags by enemy type. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "enemy_kind_handlers.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "vu0.h"
#include "gamedecl.h"
#ifdef VERSION_F1
#include "char_action_steps.h"
#include "paired_grab_f1.h"
#endif

s32 Enemy_IsRunByThisMachine(Thing *t);
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
void Enemy_ForgetTargets(Thing *t);

extern EnemySet gEnemySets[];
extern Npc gNpcPool[];
extern u8 D_006F7B20[];
extern u8 gFrameStep;
extern DrawObjFull gPlayers[];
extern s16 D_006F6EE0[][8];
s16 func_00346C50(const f32 *a, const f32 *b);
u8 Thing_TurnBy(void *t, s16 diff, s16 step);

typedef struct {
    s16 a[4];
} Angles;
extern u8 D_00719F80[];
extern u8 gEnemySetTimer[];
extern u8 D_006F75E0[4][8][8];

extern void (*D_006DD850[])(DrawObjFull *o);

void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
s32 is_locally_controlled_actor(DrawObjFull *o);

#ifndef VERSION_F2
u8 D_006DD1C0[24] = {
    6, 0, 1, 0, 1, 0, 1, 0xFF, 6, 0, 1, 0, 1, 0, 1, 0xFF, 6, 0, 1, 0, 1, 0, 1, 0xFF,
};

MotRef D_006DD1E0[6] = {
    { { 0x60, 0, 3, 3 } }, { { 0x60, 0, 1, 1 } },
    { { 0x60, 0, 2, 2 } }, { { 0x60, 0, 53, 53 } },
    { { 0x60, 0, 51, 51 } }, { { 0x60, 0, 52, 52 } },
};

MotRef D_006DD340[10] = {
    { { 0x60, 4, 14, 14 } }, { { 0x60, 4, 26, 26 } },
    { { 0x60, 4, 17, 17 } }, { { 0x60, 4, 16, 16 } },
    { { 0x60, 4, 15, 15 } }, { { 0x60, 4, 64, 64 } },
    { { 0x60, 4, 76, 76 } }, { { 0x60, 4, 67, 67 } },
    { { 0x60, 4, 66, 66 } }, { { 0x60, 4, 65, 65 } },
};

MotRef D_006DD410[6] = {
    { { 0x60, 0, 8, 8 } }, { { 0x60, 0, 2, 2 } },
    { { 0x60, 0, 5, 5 } }, { { 0x60, 0, 58, 58 } },
    { { 0x60, 0, 52, 52 } }, { { 0x60, 0, 55, 55 } },
};

MotRef D_006DD440[4] = {
    { { 0x60, 0, 1, 1 } }, { { 0x60, 0, 2, 2 } },
    { { 0x60, 0, 51, 51 } }, { { 0x60, 0, 52, 52 } },
};

MotRef D_006DD460[8] = {
    { { 0x60, 0, 4, 4 } }, { { 0x60, 0, 1, 1 } },
    { { 0x60, 0, 2, 2 } }, { { 0x60, 0, 3, 3 } },
    { { 0x60, 0, 54, 54 } }, { { 0x60, 0, 51, 51 } },
    { { 0x60, 0, 52, 52 } }, { { 0x60, 0, 53, 53 } },
};

MotRef D_006DD4A0[4] = {
    { { 0x60, 0, 1, 1 } }, { { 0x60, 0, 2, 2 } },
    { { 0x60, 0, 51, 51 } }, { { 0x60, 0, 52, 52 } },
};

MotRef D_006DD4C0[4] = {
    { { 0x60, 0, 4, 4 } }, { { 0x60, 0, 5, 5 } },
    { { 0x60, 0, 54, 54 } }, { { 0x60, 0, 55, 55 } },
};

MotRef D_006DD4E0[10] = {
    { { 0x60, 0, 5, 5 } }, { { 0x60, 0, 1, 1 } },
    { { 0x60, 0, 2, 2 } }, { { 0x60, 0, 3, 3 } },
    { { 0x60, 0, 4, 4 } }, { { 0x60, 0, 55, 55 } },
    { { 0x60, 0, 51, 51 } }, { { 0x60, 0, 52, 52 } },
    { { 0x60, 0, 53, 53 } }, { { 0x60, 0, 54, 54 } },
};

MotRef D_006DD530[12] = {
    { { 0x60, 0, 10, 10 } }, { { 0x60, 0, 11, 11 } },
    { { 0x60, 0, 12, 12 } }, { { 0x60, 0, 13, 13 } },
    { { 0x60, 0, 14, 14 } }, { { 0x60, 0, 15, 15 } },
    { { 0x60, 0, 60, 60 } }, { { 0x60, 0, 61, 61 } },
    { { 0x60, 0, 62, 62 } }, { { 0x60, 0, 63, 63 } },
    { { 0x60, 0, 64, 64 } }, { { 0x60, 0, 65, 65 } },
};

MotRef D_006DD590[10] = {
    { { 0x60, 0, 20, 20 } }, { { 0x60, 0, 21, 21 } },
    { { 0x60, 0, 22, 22 } }, { { 0x60, 0, 23, 23 } },
    { { 0x60, 0, 4, 4 } }, { { 0x60, 0, 70, 70 } },
    { { 0x60, 0, 71, 71 } }, { { 0x60, 0, 72, 72 } },
    { { 0x60, 0, 73, 73 } }, { { 0x60, 0, 54, 54 } },
};

MotRef D_006DD5E0[6] = {
    { { 0x60, 0, 1, 1 } }, { { 0x60, 0, 2, 2 } },
    { { 0x60, 0, 3, 3 } }, { { 0x60, 0, 51, 51 } },
    { { 0x60, 0, 52, 52 } }, { { 0x60, 0, 53, 53 } },
};

MotRef D_006DD610[4] = {
    { { 0x60, 0, 1, 1 } }, { { 0x60, 0, 2, 2 } },
    { { 0x60, 0, 51, 51 } }, { { 0x60, 0, 52, 52 } },
};

MotRef D_006DD630[12] = {
    { { 0x60, 0, 3, 3 } }, { { 0x60, 0, 4, 4 } },
    { { 0x60, 0, 5, 5 } }, { { 0x60, 0, 6, 6 } },
    { { 0x10, 0, 500, 500 } }, { { 0x60, 0, 2, 2 } },
    { { 0x60, 0, 53, 53 } }, { { 0x60, 0, 54, 54 } },
    { { 0x60, 0, 55, 55 } }, { { 0x60, 0, 56, 56 } },
    { { 0x10, 0, 500, 500 } }, { { 0x60, 0, 52, 52 } },
};

MotRef D_006DD690[12] = {
    { { 0x60, 0, 7, 7 } }, { { 0x60, 0, 4, 4 } },
    { { 0x60, 0, 5, 5 } }, { { 0x60, 0, 6, 6 } },
    { { 0x10, 0, 500, 500 } }, { { 0x60, 0, 2, 2 } },
    { { 0x60, 0, 57, 57 } }, { { 0x60, 0, 54, 54 } },
    { { 0x60, 0, 55, 55 } }, { { 0x60, 0, 56, 56 } },
    { { 0x10, 0, 500, 500 } }, { { 0x60, 0, 52, 52 } },
};

MotRef D_006DD6F0[4] = {
    { { 0x60, 0, 11, 11 } }, { { 0x60, 0, 12, 12 } },
    { { 0x60, 0, 61, 61 } }, { { 0x60, 0, 62, 62 } },
};

MotRef D_006DD710[10] = {
    { { 0x60, 4, 1, 1 } }, { { 0x60, 4, 2, 2 } },
    { { 0x60, 4, 3, 3 } }, { { 0x60, 4, 4, 4 } },
    { { 0x60, 4, 9, 9 } }, { { 0x60, 4, 51, 51 } },
    { { 0x60, 4, 52, 52 } }, { { 0x60, 4, 53, 53 } },
    { { 0x60, 4, 54, 54 } }, { { 0x60, 4, 59, 59 } },
};

MotRef D_006DD760[10] = {
    { { 0x60, 5, 5, 5 } }, { { 0x60, 5, 6, 6 } },
    { { 0x60, 5, 7, 7 } }, { { 0x60, 5, 8, 8 } },
    { { 0x60, 4, 9, 9 } }, { { 0x60, 5, 55, 55 } },
    { { 0x60, 5, 56, 56 } }, { { 0x60, 5, 57, 57 } },
    { { 0x60, 5, 58, 58 } }, { { 0x60, 4, 59, 59 } },
};

MotRef D_006DD7B0[4] = {
    { { 0x60, 0, 1, 1 } }, { { 0x60, 0, 2, 2 } },
    { { 0x60, 0, 51, 51 } }, { { 0x60, 0, 52, 52 } },
};

MotRef D_006DD7D0[12] = {
    { { 0x60, 0, 9, 9 } }, { { 0x60, 0, 1, 1 } },
    { { 0x60, 0, 2, 2 } }, { { 0x60, 0, 3, 3 } },
    { { 0x60, 0, 6, 6 } }, { { 0x60, 0, 5, 5 } },
    { { 0x60, 0, 59, 59 } }, { { 0x60, 0, 51, 51 } },
    { { 0x60, 0, 52, 52 } }, { { 0x60, 0, 53, 53 } },
    { { 0x60, 0, 56, 56 } }, { { 0x60, 0, 55, 55 } },
};

MotRef D_006DD830[4] = {
    { { 0x60, 0, 1, 1 } }, { { 0x60, 0, 3, 3 } },
    { { 0x60, 0, 51, 51 } }, { { 0x60, 0, 53, 53 } },
};

/* Action 5, paired motions. */
void (*D_006DD850[22])(Character *o) = {
    (void (*)(Character *o))Char_StepPairedGrab3, (void (*)(Character *o))Char_HeldByZombie,
    (void (*)(Character *o))Char_StepPairedGrab2, (void (*)(Character *o))Char_HeldByNeptune,
    (void (*)(Character *o))Char_StepPairedGrab5, (void (*)(Character *o))Char_StepPairedGrab6,
    (void (*)(Character *o))Char_StepPairedGrab7, (void (*)(Character *o))Char_StepPairedGrab8,
    (void (*)(Character *o))Char_HeldByDog, (void (*)(Character *o))Char_StepPairedGrab11,
    (void (*)(Character *o))Char_StepPairedGrab12, (void (*)(Character *o))Char_HeldByLeechman,
    (void (*)(Character *o))Char_StepPairedGrab3, (void (*)(Character *o))Char_StepPairedGrab17,
    (void (*)(Character *o))Char_StepPairedGrab19, (void (*)(Character *o))Char_StepPairedGrab18,
    (void (*)(Character *o))Char_BittenByPattern, (void (*)(Character *o))Char_StepPairedGrab23,
    (void (*)(Character *o))Char_StepPairedGrab21, (void (*)(Character *o))Char_HeldInJaws,
    (void (*)(Character *o))Char_HeldInLeapingJaws, (void (*)(Character *o))Char_StepPairedGrab26,
};

/* Each step transforms one of two joint offsets into world space. */
Vec3 D_006DD8C8 = { -1.7f, 13.0f, 1.5f };

Vec3 D_006DD8D8 = { -1.7f, 13.0f, 1.5f };

Vec3 D_006DD8E8 = { -1.7f, 13.0f, 1.5f };

Vec3 D_006DD8F8 = { -1.7f, 13.0f, 1.5f };

Vec3 D_006DD910[2] = {
    { 20.0f, 0.0f, 75.0f },
    { 50.0f, 0.0f, 70.0f },
};

/* Knockdown increase by difficulty and unkC28. */
s16 D_006F6EE0[4][8] = {
    { 142, 160, 184, 218, 270, 355, 526, 1023 },
    { 127, 142, 160, 184, 218, 270, 355, 526 },
    { 78, 87, 99, 116, 142, 184, 270, 355 },
    { 24, 24, 82, 92, 99, 116, 142, 218 },
};

/* Enemy_StartSetTimerByDifficulty picks a timer for the enemy set by difficulty and kind.
   D_006F7617 is the last choice for kind 6 on the first difficulty. */
u8 D_006F75E0[4][8][8] = {
#ifdef VERSION_F2
    {
        { 1, 1, 2, 2, 3, 3, 4, 4 },
        { 8, 9, 10, 11, 20, 22, 24, 30 },
        { 12, 13, 14, 15, 26, 28, 30, 40 },
        { 24, 26, 28, 32, 46, 50, 54, 70 },
        { 48, 52, 54, 56, 80, 83, 86, 100 },
        { 58, 60, 62, 64, 92, 95, 98, 120 },
        { 100, 108, 116, 120, 124, 128, 132, 140 },
        { 250, 250, 250, 250, 250, 250, 250, 250 },
    },
    {
        { 1, 1, 2, 2, 2, 3, 3, 3 },
        { 1, 2, 3, 4, 12, 14, 16, 20 },
        { 7, 8, 9, 10, 18, 20, 22, 30 },
        { 14, 17, 20, 23, 36, 40, 44, 60 },
        { 34, 36, 38, 40, 47, 50, 53, 80 },
        { 50, 53, 57, 60, 70, 73, 76, 100 },
        { 74, 76, 78, 80, 100, 108, 116, 120 },
        { 250, 250, 250, 250, 250, 250, 250, 250 },
    },
    {
        { 1, 1, 1, 2, 2, 2, 3, 3 },
        { 2, 2, 2, 3, 3, 4, 4, 10 },
        { 4, 4, 5, 5, 5, 5, 6, 20 },
        { 7, 7, 8, 8, 9, 9, 10, 30 },
        { 10, 11, 12, 13, 14, 16, 18, 40 },
        { 24, 26, 28, 32, 36, 40, 44, 50 },
        { 48, 51, 54, 57, 60, 63, 66, 80 },
        { 250, 250, 250, 250, 250, 250, 250, 250 },
    },
    {
        { 1, 1, 1, 2, 2, 2, 3, 3 },
        { 2, 2, 2, 3, 3, 4, 4, 5 },
        { 4, 4, 5, 5, 5, 5, 6, 6 },
        { 7, 7, 8, 8, 9, 9, 10, 10 },
        { 10, 11, 12, 13, 14, 16, 18, 22 },
        { 24, 26, 28, 32, 36, 40, 44, 48 },
        { 48, 51, 54, 57, 60, 63, 66, 72 },
        { 250, 250, 250, 250, 250, 250, 250, 250 },
    },
#else
    {
        { 5, 5, 5, 6, 6, 6, 7, 7 },
        { 8, 8, 9, 9, 9, 10, 10, 10 },
        { 12, 13, 14, 15, 16, 18, 20, 24 },
        { 24, 26, 28, 32, 36, 40, 44, 48 },
        { 48, 51, 54, 57, 60, 63, 66, 72 },
        { 200, 208, 216, 220, 224, 228, 232, 240 },
        { 240, 240, 240, 240, 240, 240, 240, 240 },
        { 240, 240, 240, 240, 240, 240, 240, 240 },
    },
    {
        { 1, 1, 2, 2, 2, 3, 3, 3 },
        { 2, 3, 3, 3, 4, 4, 4, 5 },
        { 4, 5, 5, 5, 6, 6, 6, 7 },
        { 7, 8, 8, 9, 9, 9, 10, 10 },
        { 10, 11, 12, 13, 14, 16, 18, 22 },
        { 24, 26, 28, 32, 36, 40, 44, 48 },
        { 48, 51, 54, 57, 60, 63, 66, 72 },
        { 200, 208, 216, 220, 224, 228, 232, 240 },
    },
    {
        { 1, 1, 1, 2, 2, 2, 3, 3 },
        { 2, 2, 2, 3, 3, 4, 4, 5 },
        { 4, 4, 5, 5, 5, 5, 6, 6 },
        { 7, 7, 8, 8, 9, 9, 10, 10 },
        { 10, 11, 12, 13, 14, 16, 18, 22 },
        { 24, 26, 28, 32, 36, 40, 44, 48 },
        { 48, 51, 54, 57, 60, 63, 66, 72 },
        { 200, 208, 216, 220, 224, 228, 232, 240 },
    },
    {
        { 1, 1, 1, 2, 2, 2, 3, 3 },
        { 2, 2, 2, 3, 3, 4, 4, 5 },
        { 4, 4, 5, 5, 5, 5, 6, 6 },
        { 7, 7, 8, 8, 9, 9, 10, 10 },
        { 10, 11, 12, 13, 14, 16, 18, 22 },
        { 24, 26, 28, 32, 36, 40, 44, 48 },
        { 48, 51, 54, 57, 60, 63, 66, 72 },
        { 200, 208, 216, 220, 224, 228, 232, 240 },
    },
#endif
};
#endif

/* How long the enemy holds on to its target, in seconds. */
u8 D_006F76E0[4][8] = {
    { 20, 22, 24, 28, 30, 32, 34, 36 },
    { 40, 40, 42, 44, 44, 46, 48, 48 },
    { 80, 84, 88, 90, 92, 94, 96, 100 },
    { 120, 124, 128, 132, 136, 140, 146, 150 },
};

#ifdef VERSION_F2
/* Knockdown increase by difficulty and unkC28, before applying the percentage. */
u16 D_007374B0[4][8] = {
    { 142, 160, 184, 218, 270, 355, 526, 1023 },
    { 127, 142, 160, 184, 218, 270, 355, 526 },
    { 78, 87, 99, 116, 142, 184, 270, 355 },
    { 78, 87, 99, 116, 142, 184, 270, 355 },
};
#endif

#define TEN(fn) fn, fn, fn, fn, fn, fn, fn, fn, fn, fn

#ifndef VERSION_F2
s32 Enemy_ZeroHandlerB(Enemy *t);
void Caterpillar_BeginGlide();
void Char_StartAction1Step37();
void Char_StartAction7ByDoorId();
void Char_StartStep8();
void Char_StartStepF();
void Char_StartStepFByTable();
void Enemy_EmptyHandlerA(Enemy *t);
void Enemy_EmptyHandlerB(Enemy *t);
void Enemy_EmptyHandlerC(Enemy *t, s32 flag);
void GammaHunter_EnterStep8();
void GiantSpider_StartAction1Step8();
void Licker_EnterStep15();
void TentacleTip_EnterStep9();
void Zombie_ReactToHit();
void Zombie_StartAction3IfFlagZero();
void set_actor_primary_one_secondary13_and_clear_nested_phases();
#endif
void Crow_EnterStepD();
void GMutant_StartGlide();
void QueenLeech_StartGlide();
void enter_actor_6f18a0_primary_four_or_seven();
#ifdef VERSION_F2
void Caterpillar_StartGlide();
void Dog_EnterStep8();
void Enemy16_EnterStep7();
void Enemy30_EnterStep8();
void Enemy32_EnterStep12();
void Enemy45_StartSlideToSavedPlace();
void Enemy_EmptyHandlerD();
void GammaHunter_EnterStep7();
void GiantSpider_EnterStep8();
void Licker_EnterStepF();
void TentacleTip_EnterStep7();
void func_00630FE0();
void func_0065B640();
void func_006883F0();
void func_00708D80();
void func_00710190();
#endif

#ifdef VERSION_F2
/* Starts the move to a saved pose. */
EnemyAction gEnemySlideStarts[100] = {
    /*  0 */ (EnemyAction)Licker_EnterStepF,
    /*  1 */ (EnemyAction)func_006883F0,
    /*  2 */ (EnemyAction)Dog_EnterStep8,
    /*  3 */ Enemy_EmptyHandlerD,
    /*  4 */ Enemy_EmptyHandlerD,
    /*  5 */ (EnemyAction)Crow_EnterStepD,
    /*  6 */ Enemy_EmptyHandlerD,
    /*  7 */ (EnemyAction)GiantSpider_EnterStep8,
    /*  8 */ Enemy_EmptyHandlerD,
    /*  9 */ Enemy_EmptyHandlerD,
    /* 10 */ Enemy_EmptyHandlerD,
    /* 11 */ Enemy_EmptyHandlerD,
    /* 12 */ Enemy_EmptyHandlerD,
    /* 13 */ Enemy_EmptyHandlerD,
    /* 14 */ Enemy_EmptyHandlerD,
    /* 15 */ Enemy_EmptyHandlerD,
    /* 16 */ (EnemyAction)Enemy16_EnterStep7,
    /* 17 */ Enemy_EmptyHandlerD,
    /* 18 */ (EnemyAction)func_0065B640,
    /* 19 */ (EnemyAction)QueenLeech_StartGlide,
    /* 20 */ Enemy_EmptyHandlerD,
    /* 21 */ Enemy_EmptyHandlerD,
    /* 22 */ Enemy_EmptyHandlerD,
    /* 23 */ (EnemyAction)GammaHunter_EnterStep7,
    /* 24 */ Enemy_EmptyHandlerD,
    /* 25 */ Enemy_EmptyHandlerD,
    /* 26 */ Enemy_EmptyHandlerD,
    /* 27 */ Enemy_EmptyHandlerD,
    /* 28 */ Enemy_EmptyHandlerD,
    /* 29 */ GMutant_StartGlide,
    /* 30 */ (EnemyAction)Enemy30_EnterStep8,
    /* 31 */ Enemy_EmptyHandlerD,
    /* 32 */ (EnemyAction)Enemy32_EnterStep12,
    /* 33 */ (EnemyAction)Caterpillar_StartGlide,
    /* 34 */ Enemy_EmptyHandlerD,
    /* 35 */ Enemy_EmptyHandlerD,
    /* 36 */ (EnemyAction)func_00630FE0,
    /* 37 */ Enemy_EmptyHandlerD,
    /* 38 */ Enemy_EmptyHandlerD,
    /* 39 */ Enemy_EmptyHandlerD,
    /* 40 */ Enemy_EmptyHandlerD,
    /* 41 */ (EnemyAction)func_00708D80,
    /* 42 */ Enemy_EmptyHandlerD,
    /* 43 */ enter_actor_6f18a0_primary_four_or_seven,
    /* 44 */ (EnemyAction)func_00710190,
    /* 45 */ (EnemyAction)Enemy45_StartSlideToSavedPlace,
    /* 46 */ Enemy_EmptyHandlerD,
    /* 47 */ Enemy_EmptyHandlerD,
    /* 48 */ Enemy_EmptyHandlerD,
    /* 49 */ Enemy_EmptyHandlerD,
    /* 50 */ Enemy_EmptyHandlerD,
    /* 51 */ Enemy_EmptyHandlerD,
    /* 52 */ Enemy_EmptyHandlerD,
    /* 53 */ Enemy_EmptyHandlerD,
    /* 54 */ Enemy_EmptyHandlerD,
    /* 55 */ (EnemyAction)TentacleTip_EnterStep7,
    /* 56 */ Enemy_EmptyHandlerD,
    /* 57 */ Enemy_EmptyHandlerD,
    /* 58 */ Enemy_EmptyHandlerD,
    /* 59 */ Enemy_EmptyHandlerD,
    /* 60 */ Enemy_EmptyHandlerD,
    /* 61 */ Enemy_EmptyHandlerD,
    /* 62 */ Enemy_EmptyHandlerD,
    /* 63 */ Enemy_EmptyHandlerD,
    /* 64 */ (EnemyAction)func_0065B640,
    /* 65 */ (EnemyAction)Dog_EnterStep8,
    /* 66 */ Enemy_EmptyHandlerD,
    /* 67 */ Enemy_EmptyHandlerD,
    /* 68 */ Enemy_EmptyHandlerD,
    /* 69 */ Enemy_EmptyHandlerD,
    TEN(Enemy_EmptyHandlerD),
    TEN(Enemy_EmptyHandlerD),
    TEN(Enemy_EmptyHandlerD),
};
#else
/* Starts the move to a saved pose. */
EnemyAction gEnemySlideStarts[100] = {
    /*  0 */ (EnemyAction)Licker_EnterStep15,
    /*  1 */ Char_StartAction1Step37,
    /*  2 */ (EnemyAction)Char_StartStepFByTable,
    /*  3 */ Enemy_EmptyHandlerA,
    /*  4 */ Enemy_EmptyHandlerA,
    /*  5 */ (EnemyAction)Crow_EnterStepD,
    /*  6 */ Enemy_EmptyHandlerA,
    /*  7 */ GiantSpider_StartAction1Step8,
    /*  8 */ Enemy_EmptyHandlerA,
    /*  9 */ Enemy_EmptyHandlerA,
    /* 10 */ (EnemyAction)Caterpillar_BeginGlide,
    /* 11 */ Enemy_EmptyHandlerA,
    /* 12 */ Enemy_EmptyHandlerA,
    /* 13 */ Enemy_EmptyHandlerA,
    /* 14 */ Enemy_EmptyHandlerA,
    /* 15 */ Enemy_EmptyHandlerA,
    /* 16 */ Enemy_EmptyHandlerA,
    /* 17 */ Enemy_EmptyHandlerA,
    /* 18 */ Enemy_EmptyHandlerA,
    /* 19 */ QueenLeech_StartGlide,
    /* 20 */ Enemy_EmptyHandlerA,
    /* 21 */ Enemy_EmptyHandlerA,
    /* 22 */ Enemy_EmptyHandlerA,
    /* 23 */ (EnemyAction)GammaHunter_EnterStep8,
    /* 24 */ Enemy_EmptyHandlerA,
    /* 25 */ Enemy_EmptyHandlerA,
    /* 26 */ Enemy_EmptyHandlerA,
    /* 27 */ (EnemyAction)Char_StartStepF,
    /* 28 */ Enemy_EmptyHandlerA,
    /* 29 */ GMutant_StartGlide,
    /* 30 */ (EnemyAction)Char_StartStep8,
    /* 31 */ Enemy_EmptyHandlerA,
    /* 32 */ Enemy_EmptyHandlerA,
    /* 33 */ Enemy_EmptyHandlerA,
    /* 34 */ Enemy_EmptyHandlerA,
    /* 35 */ Enemy_EmptyHandlerA,
    /* 36 */ (EnemyAction)set_actor_primary_one_secondary13_and_clear_nested_phases,
    /* 37 */ Enemy_EmptyHandlerA,
    /* 38 */ Enemy_EmptyHandlerA,
    /* 39 */ Enemy_EmptyHandlerA,
    /* 40 */ Enemy_EmptyHandlerA,
    /* 41 */ Enemy_EmptyHandlerA,
    /* 42 */ Enemy_EmptyHandlerA,
    /* 43 */ enter_actor_6f18a0_primary_four_or_seven,
    /* 44 */ Enemy_EmptyHandlerA,
    /* 45 */ Enemy_EmptyHandlerA,
    /* 46 */ Enemy_EmptyHandlerA,
    /* 47 */ Enemy_EmptyHandlerA,
    /* 48 */ Enemy_EmptyHandlerA,
    /* 49 */ Enemy_EmptyHandlerA,
    /* 50 */ Enemy_EmptyHandlerA,
    /* 51 */ Enemy_EmptyHandlerA,
    /* 52 */ Enemy_EmptyHandlerA,
    /* 53 */ Enemy_EmptyHandlerA,
    /* 54 */ Enemy_EmptyHandlerA,
    /* 55 */ (EnemyAction)TentacleTip_EnterStep9,
    /* 56 */ Enemy_EmptyHandlerA,
    /* 57 */ Enemy_EmptyHandlerA,
    /* 58 */ Enemy_EmptyHandlerA,
    /* 59 */ Enemy_EmptyHandlerA,
    TEN(Enemy_EmptyHandlerA),
    TEN(Enemy_EmptyHandlerA),
    TEN(Enemy_EmptyHandlerA),
    TEN(Enemy_EmptyHandlerA),
};

/* Starts the zombie door action. */
EnemyAction gEnemyDoorActions[100] = {
    /*  0 */ Enemy_EmptyHandlerB,
    /*  1 */ Char_StartAction7ByDoorId,
    /*  2 */ Enemy_EmptyHandlerB,
    /*  3 */ Enemy_EmptyHandlerB,
    /*  4 */ Enemy_EmptyHandlerB,
    /*  5 */ Enemy_EmptyHandlerB,
    /*  6 */ Enemy_EmptyHandlerB,
    /*  7 */ Enemy_EmptyHandlerB,
    /*  8 */ Enemy_EmptyHandlerB,
    /*  9 */ Enemy_EmptyHandlerB,
    TEN(Enemy_EmptyHandlerB),
    TEN(Enemy_EmptyHandlerB),
    TEN(Enemy_EmptyHandlerB),
    TEN(Enemy_EmptyHandlerB),
    TEN(Enemy_EmptyHandlerB),
    TEN(Enemy_EmptyHandlerB),
    TEN(Enemy_EmptyHandlerB),
    TEN(Enemy_EmptyHandlerB),
    TEN(Enemy_EmptyHandlerB),
};

/* Reacts to a zombie hit. */
EnemyTest gEnemyHitReactions[100] = {
    /*  0 */ Enemy_ZeroHandlerB,
    /*  1 */ (EnemyTest)Zombie_ReactToHit,
    /*  2 */ Enemy_ZeroHandlerB,
    /*  3 */ Enemy_ZeroHandlerB,
    /*  4 */ Enemy_ZeroHandlerB,
    /*  5 */ Enemy_ZeroHandlerB,
    /*  6 */ Enemy_ZeroHandlerB,
    /*  7 */ Enemy_ZeroHandlerB,
    /*  8 */ Enemy_ZeroHandlerB,
    /*  9 */ Enemy_ZeroHandlerB,
    TEN(Enemy_ZeroHandlerB),
    TEN(Enemy_ZeroHandlerB),
    TEN(Enemy_ZeroHandlerB),
    TEN(Enemy_ZeroHandlerB),
    TEN(Enemy_ZeroHandlerB),
    TEN(Enemy_ZeroHandlerB),
    TEN(Enemy_ZeroHandlerB),
    TEN(Enemy_ZeroHandlerB),
    TEN(Enemy_ZeroHandlerB),
};

/* Tests the received flag before starting zombie action 3. */
EnemyFlagAction gEnemyFlagActions[100] = {
    /*  0 */ Enemy_EmptyHandlerC,
    /*  1 */ Zombie_StartAction3IfFlagZero,
    /*  2 */ Enemy_EmptyHandlerC,
    /*  3 */ Enemy_EmptyHandlerC,
    /*  4 */ Enemy_EmptyHandlerC,
    /*  5 */ Enemy_EmptyHandlerC,
    /*  6 */ Enemy_EmptyHandlerC,
    /*  7 */ Enemy_EmptyHandlerC,
    /*  8 */ Enemy_EmptyHandlerC,
    /*  9 */ Enemy_EmptyHandlerC,
    TEN(Enemy_EmptyHandlerC),
    TEN(Enemy_EmptyHandlerC),
    TEN(Enemy_EmptyHandlerC),
    TEN(Enemy_EmptyHandlerC),
    TEN(Enemy_EmptyHandlerC),
    TEN(Enemy_EmptyHandlerC),
    TEN(Enemy_EmptyHandlerC),
    TEN(Enemy_EmptyHandlerC),
    TEN(Enemy_EmptyHandlerC),
};
#endif

#ifndef VERSION_F2
s32 Enemy_ZeroHandlerA(Enemy *t);

s32 admit_actor_60bd20_received_command_by_state_distance_and_yaw_candidate();

s32 admit_cached_steering_target_inside_five_hundred_and_update_distance_band();

s32 admit_near_actor_contact_target_and_cache_delta_bearing_and_close_range_flag();

s32 admit_received_actor_command_by_opcode_distance_and_yaw_difference_candidate();

s32 prepare_pose_interpolation_delta();

s32 test_actor_6f18a0_cached_target_range();
#endif
s32 Crow_CheckSavedPose();
s32 GMutant_CanGlideToSentPose();
s32 GammaHunter_CheckSavedPose();
s32 GiantSpider_CheckSavedPose();
s32 Licker_CheckSavedPose();
s32 QueenLeech_CanGlideToSavedPlace();
s32 TentacleTip_CheckSavedPose();
s32 update_saved_target_band();
#ifdef VERSION_F2
s32 Caterpillar_MeasureSavedPoseDistance();

s32 Dog_CheckSavedPose();

s32 Enemy16_CheckSavedPose();

s32 Enemy30_CheckSavedPose();

s32 Enemy32_CheckSavedPose();

s32 Enemy_ZeroHandlerC();

s32 func_005E9B10();

s32 func_00630ED0();

s32 func_0065B580();

s32 func_006D5740();

s32 func_00708C60();

s32 func_007100D0();
#endif

#ifdef VERSION_F2
/* Checks whether an enemy can move to a saved pose. */
EnemyTest gEnemyPoseChecks[100] = {
    /*  0 */ (EnemyTest)Licker_CheckSavedPose,
    /*  1 */ (EnemyTest)update_saved_target_band,
    /*  2 */ (EnemyTest)Dog_CheckSavedPose,
    /*  3 */ Enemy_ZeroHandlerC,
    /*  4 */ Enemy_ZeroHandlerC,
    /*  5 */ (EnemyTest)Crow_CheckSavedPose,
    /*  6 */ Enemy_ZeroHandlerC,
    /*  7 */ GiantSpider_CheckSavedPose,
    /*  8 */ Enemy_ZeroHandlerC,
    /*  9 */ Enemy_ZeroHandlerC,
    /* 10 */ Enemy_ZeroHandlerC,
    /* 11 */ Enemy_ZeroHandlerC,
    /* 12 */ Enemy_ZeroHandlerC,
    /* 13 */ Enemy_ZeroHandlerC,
    /* 14 */ Enemy_ZeroHandlerC,
    /* 15 */ Enemy_ZeroHandlerC,
    /* 16 */ (EnemyTest)Enemy16_CheckSavedPose,
    /* 17 */ Enemy_ZeroHandlerC,
    /* 18 */ func_0065B580,
    /* 19 */ QueenLeech_CanGlideToSavedPlace,
    /* 20 */ Enemy_ZeroHandlerC,
    /* 21 */ Enemy_ZeroHandlerC,
    /* 22 */ Enemy_ZeroHandlerC,
    /* 23 */ (EnemyTest)GammaHunter_CheckSavedPose,
    /* 24 */ Enemy_ZeroHandlerC,
    /* 25 */ Enemy_ZeroHandlerC,
    /* 26 */ Enemy_ZeroHandlerC,
    /* 27 */ Enemy_ZeroHandlerC,
    /* 28 */ Enemy_ZeroHandlerC,
    /* 29 */ (EnemyTest)GMutant_CanGlideToSentPose,
    /* 30 */ (EnemyTest)Enemy30_CheckSavedPose,
    /* 31 */ Enemy_ZeroHandlerC,
    /* 32 */ (EnemyTest)Enemy32_CheckSavedPose,
    /* 33 */ (EnemyTest)Caterpillar_MeasureSavedPoseDistance,
    /* 34 */ Enemy_ZeroHandlerC,
    /* 35 */ Enemy_ZeroHandlerC,
    /* 36 */ (EnemyTest)func_00630ED0,
    /* 37 */ Enemy_ZeroHandlerC,
    /* 38 */ Enemy_ZeroHandlerC,
    /* 39 */ Enemy_ZeroHandlerC,
    /* 40 */ Enemy_ZeroHandlerC,
    /* 41 */ (EnemyTest)func_00708C60,
    /* 42 */ Enemy_ZeroHandlerC,
    /* 43 */ (EnemyTest)func_006D5740,
    /* 44 */ func_007100D0,
    /* 45 */ (EnemyTest)func_005E9B10,
    /* 46 */ Enemy_ZeroHandlerC,
    /* 47 */ Enemy_ZeroHandlerC,
    /* 48 */ Enemy_ZeroHandlerC,
    /* 49 */ Enemy_ZeroHandlerC,
    /* 50 */ Enemy_ZeroHandlerC,
    /* 51 */ Enemy_ZeroHandlerC,
    /* 52 */ Enemy_ZeroHandlerC,
    /* 53 */ Enemy_ZeroHandlerC,
    /* 54 */ Enemy_ZeroHandlerC,
    /* 55 */ TentacleTip_CheckSavedPose,
    /* 56 */ Enemy_ZeroHandlerC,
    /* 57 */ Enemy_ZeroHandlerC,
    /* 58 */ Enemy_ZeroHandlerC,
    /* 59 */ Enemy_ZeroHandlerC,
    /* 60 */ Enemy_ZeroHandlerC,
    /* 61 */ Enemy_ZeroHandlerC,
    /* 62 */ Enemy_ZeroHandlerC,
    /* 63 */ Enemy_ZeroHandlerC,
    /* 64 */ func_0065B580,
    /* 65 */ (EnemyTest)Dog_CheckSavedPose,
    /* 66 */ Enemy_ZeroHandlerC,
    /* 67 */ Enemy_ZeroHandlerC,
    /* 68 */ Enemy_ZeroHandlerC,
    /* 69 */ Enemy_ZeroHandlerC,
    TEN(Enemy_ZeroHandlerC),
    TEN(Enemy_ZeroHandlerC),
    TEN(Enemy_ZeroHandlerC),
};
#else
/* Checks whether an enemy can move to a saved pose. */
EnemyTest gEnemyPoseChecks[100] = {
    /*  0 */ (EnemyTest)Licker_CheckSavedPose,
    /*  1 */ (EnemyTest)update_saved_target_band,
    /*  2 */ (EnemyTest)admit_received_actor_command_by_opcode_distance_and_yaw_difference_candidate,
    /*  3 */ Enemy_ZeroHandlerA,
    /*  4 */ Enemy_ZeroHandlerA,
    /*  5 */ (EnemyTest)Crow_CheckSavedPose,
    /*  6 */ Enemy_ZeroHandlerA,
    /*  7 */ GiantSpider_CheckSavedPose,
    /*  8 */ Enemy_ZeroHandlerA,
    /*  9 */ Enemy_ZeroHandlerA,
    /* 10 */ (EnemyTest)prepare_pose_interpolation_delta,
    /* 11 */ Enemy_ZeroHandlerA,
    /* 12 */ Enemy_ZeroHandlerA,
    /* 13 */ Enemy_ZeroHandlerA,
    /* 14 */ Enemy_ZeroHandlerA,
    /* 15 */ Enemy_ZeroHandlerA,
    /* 16 */ Enemy_ZeroHandlerA,
    /* 17 */ Enemy_ZeroHandlerA,
    /* 18 */ Enemy_ZeroHandlerA,
    /* 19 */ QueenLeech_CanGlideToSavedPlace,
    /* 20 */ Enemy_ZeroHandlerA,
    /* 21 */ Enemy_ZeroHandlerA,
    /* 22 */ Enemy_ZeroHandlerA,
    /* 23 */ (EnemyTest)GammaHunter_CheckSavedPose,
    /* 24 */ Enemy_ZeroHandlerA,
    /* 25 */ Enemy_ZeroHandlerA,
    /* 26 */ Enemy_ZeroHandlerA,
    /* 27 */ (EnemyTest)admit_cached_steering_target_inside_five_hundred_and_update_distance_band,
    /* 28 */ Enemy_ZeroHandlerA,
    /* 29 */ GMutant_CanGlideToSentPose,
    /* 30 */ (EnemyTest)admit_actor_60bd20_received_command_by_state_distance_and_yaw_candidate,
    /* 31 */ Enemy_ZeroHandlerA,
    /* 32 */ Enemy_ZeroHandlerA,
    /* 33 */ Enemy_ZeroHandlerA,
    /* 34 */ Enemy_ZeroHandlerA,
    /* 35 */ Enemy_ZeroHandlerA,
    /* 36 */ (EnemyTest)admit_near_actor_contact_target_and_cache_delta_bearing_and_close_range_flag,
    /* 37 */ Enemy_ZeroHandlerA,
    /* 38 */ Enemy_ZeroHandlerA,
    /* 39 */ Enemy_ZeroHandlerA,
    /* 40 */ Enemy_ZeroHandlerA,
    /* 41 */ Enemy_ZeroHandlerA,
    /* 42 */ Enemy_ZeroHandlerA,
    /* 43 */ test_actor_6f18a0_cached_target_range,
    /* 44 */ Enemy_ZeroHandlerA,
    /* 45 */ Enemy_ZeroHandlerA,
    /* 46 */ Enemy_ZeroHandlerA,
    /* 47 */ Enemy_ZeroHandlerA,
    /* 48 */ Enemy_ZeroHandlerA,
    /* 49 */ Enemy_ZeroHandlerA,
    /* 50 */ Enemy_ZeroHandlerA,
    /* 51 */ Enemy_ZeroHandlerA,
    /* 52 */ Enemy_ZeroHandlerA,
    /* 53 */ Enemy_ZeroHandlerA,
    /* 54 */ Enemy_ZeroHandlerA,
    /* 55 */ (EnemyTest)TentacleTip_CheckSavedPose,
    /* 56 */ Enemy_ZeroHandlerA,
    /* 57 */ Enemy_ZeroHandlerA,
    /* 58 */ Enemy_ZeroHandlerA,
    /* 59 */ Enemy_ZeroHandlerA,
    TEN(Enemy_ZeroHandlerA),
    TEN(Enemy_ZeroHandlerA),
    TEN(Enemy_ZeroHandlerA),
    TEN(Enemy_ZeroHandlerA),
};
#endif

#ifndef VERSION_F2
typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F1;
#endif

#ifndef VERSION_F2
CategoryMot12F1 D_006DCFC0[40] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 102, 102 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 104, 104 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 150, 150 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 103, 103 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 151, 151 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 152, 152 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 153, 153 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 154, 154 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 155, 155 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 203, 203 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 204, 204 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 205, 205 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 206, 206 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 207, 207 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 208, 208 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 209, 209 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 304, 304 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 307, 307 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 308, 308 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 309, 309 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 310, 310 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 311, 311 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 220, 220 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 221, 221 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 222, 222 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 223, 223 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 224, 224 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 225, 225 },
};
#endif

#ifndef VERSION_F2
u8 D_006F7B20[64] = {
    0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 5, 5, 0, 0, 0, 0, 0, 5, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
#endif

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/enemy_switch_target_f2.c. */
/* With a chance of the given number in 32, an enemy that this machine runs turns on whoever hit it: if that is a
   player or NPC in its room, in the game and not poisoned, it becomes the target, the set's follow flag goes up and
   the hold timers start. Returns 1 when it did.
   File 1 only. */
s32 Enemy_SwitchTargetToAttacker(Thing *t, u8 chance) {
    DrawObjFull *target;

    if (!(u8)Enemy_IsRunByThisMachine(t)) {
        return 0;
    }
    if (t->enemyFlags & 0x20) {
        return 0;
    }
    if (t->scripted == 1) {
        return 0;
    }
    if ((random_number(1) & 0x1F) >= chance) {
        return 0;
    }
    target = (DrawObjFull *)t->attacker;
    if (target->room != t->scenario) {
        return 0;
    }
    if (target->type != 0 && target->type != 1) {
        return 0;
    }
    if (target->active == 0) {
        return 0;
    }
    if (Char_IsOutOfGame(target, 0)) {
        return 0;
    }
    if (test_actor_category_two_substate_forty_one_candidate(target)) {
        return 0;
    }
    if (target->status & 8) {
        return 0;
    }
    t->target = target;
    t->enemyFlags |= 0x20;
    gEnemySets[t->set].dead |= 0x20;
    Enemy_ForgetTargets(t);
    t->targetIndex = target->kind;
    if (target->type == 0) {
        t->target = &gPlayers[target->index];
        t->unkC25 = 0;
    } else {
        t->target = &gNpcPool[target->index];
        t->unkC25 = 1;
    }
    t->interest[(u8)t->unkC25][t->targetIndex] = 0x1FFF;
    t->unkC30 = (s16)D_006F7B20[t->kind] * (s16)(60 / gFrameStep);
    FIELD(t, s16, VER(0xC32, 0xC50)) = 300 / gFrameStep;
    return 1;
}

/* Turns an actor toward a point by at most the given step.
   File 1 only. */
void Actor_TurnTowardPoint(DrawObjFull *o, f32 *to, s16 step) {
    Thing_TurnBy(o, func_00346C50(o->pos, to) - o->unk92, step);
}

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/common_update_f2.c. */
/* Starts the next step of one enemy with the position and angles of another, and writes the position to its enemy set.
   File 1 only. */
void Enemy_CopyPoseAndAdvanceStep(DrawObjFull *src, DrawObjFull *dst) {
    EnemySet *set;

    dst->act[1]++;
    *(Vec3 *)dst->pos = *(Vec3 *)src->pos;
    *(Angles *)&dst->unk90 = *(Angles *)&src->unk90;
    set = &gEnemySets[dst->character];
    /* @bug: the x coordinate is stored three times; y and z never reach the set. */
    set->pos[0] = dst->pos[0];
    set->pos[1] = dst->pos[0];
    set->pos[2] = dst->pos[0];
}

/* Stores one byte of a table of control bytes; the only caller is a script command.
   Both games. */
void store_shared_control_byte_by_low8_index_candidate(u8 index, u8 value) {
    D_00719F80[index] = value;
}

/* Sets the timer of an enemy set to one of eight values from the table of difficulty and enemy type, picked at random.
   File 1 only. */
void EnemySet_StartRandomTimer(u8 owner, u8 kind) {
    u8 r = random_number(1) & 7;

    gEnemySetTimer[owner] = D_006F75E0[gGameDifficulty[0] & 3][kind][r];
}

/* Moves an actor by what its motion moves it this frame, turned by its angles, scaled along x and z unless the
   no-scale flag is set, and times its speed factor.
   Both games. */
void Actor_MoveByMotionStep(DrawObjFull *o) {
    f32 v[4];
    f32 m[16];
    f32 s[16];

    flmatInit(m);
    func_00340310(o->unk90, o->unk96, o->unk94, (Mat44 *)m);
    if (!(o->moveFlags & 8)) {
        flmatMakeScale(s, o->scale[0], 1.0f, o->scale[2]);
        flmatMul2(m, s);
    }
    o->moveFlags &= ~8;
    flvecApplyMat33(v, (f32 *)o->unk4E4, m);
    v[0] *= o->moveScale;
    v[1] *= o->moveScale;
    v[2] *= o->moveScale;
    o->pos[0] += v[0];
    o->pos[1] += v[1];
    o->pos[2] += v[2];
}

/* Makes the enemy hold on to its target and returns for how many frames: one of eight numbers of seconds, picked at
   random from one of four rows.
   Both games. */
s16 Enemy_HoldTargetForRandomFrames(Thing *t) {
    s16 a;
    s16 b;

    t->enemyFlags |= 0x20;
    a = D_006F76E0[random_number(2) & 3][random_number(0) & 7];
    b = 60 / gFrameStep;
    return a * b;
}

/* Returns the first of the four players listed for the enemy that is in play, or 0 if there is none.
   Both games; in File 2 the player must also be neither dead nor fading out (status 0x140).
   Both games. */
u8 Enemy_FindFirstPlayerInPlay(Thing *t) {
    s16 i;

    for (i = 0; i < 4; i++) {
        u8 id = t->unkBB6[i];

        if (gPlayers[id].active != 0 && VER(1, !(gPlayers[id].status & 0x140))) {
            return id;
        }
    }
    return 0;
}

/* Tells whether the enemy's set is in another room than the one now loaded.
   Both games. */
s32 Enemy_IsSetInOtherRoom(DrawObjFull *o) {
    return gOptions.room != gEnemySets[o->character].room;
}

#ifdef VERSION_F2
extern u16 D_007374B0[][8];

/* Adds a hit to the enemy's knock-down counter: 200 for enemy type 43 in any variant but its first, otherwise the
   table's points for the difficulty and the kind of hit (File 2 also scales them by the hit's strength).
   Enemy_DecayKnockDown counts it down.
   File 2 only. */
s32 Enemy_AddKnockDown(Thing *t) {
    s16 c;

    if (t->kind == 0x2B && t->def != 0) {
        t->knockDown += 200;
    } else {
        c = FIELD(t, s16, VER(0xC52, 0xC52));
        if (c > 0) {
            t->knockDown = t->knockDown + (s16)(c * D_007374B0[gGame.difficulty & 3][t->unkC28] / 100);
            /* match: an integer address, so the store does not share the address of the read. */
            *(s16 *)((s32)t + 0xC52) = 0;
        }
    }
    return 1;
}
#else
/* Adds a hit to the enemy's knock-down counter: 200 for enemy type 43 in any variant but its first, otherwise the
   table's points for the difficulty and the kind of hit (File 2 also scales them by the hit's strength).
   Enemy_DecayKnockDown counts it down.
   File 1 only. */
s32 Enemy_AddKnockDown(Thing *t) {
    if (t->damage > 0x28) {
        if (t->kind == 0x2B && t->def != 0) {
            t->knockDown += 200;
        } else {
            t->knockDown = t->knockDown + D_006F6EE0[gGame.difficulty & 3][t->unkC28];
        }
        return 1;
    }
    return 0;
}
#endif

/* Counts the knock-down counter down to 0, one point every other frame.
   Both games. */
void Enemy_DecayKnockDown(Thing *t) {
    if (t->knockDown != 0 && (gGame.playFrames & 1)) {
        t->knockDown--;
        if (t->knockDown <= 0) {
            t->knockDown = 0;
        }
    }
}

/* Rebuilds the enemy's interest in each player and NPC from the four packed words of a message: the table row in the
   top 3 bits, the value in the middle and the column in the low 4 bits. Everything else becomes 0.
   Both games. */
void Enemy_UnpackInterestRows(Thing *t, u16 *words) {
    s16 i;
    s16 k;
    s32 v;
    u16 w;
    u16 row;

    for (i = 0; i < 4; i++) {
        t->interest[0][i] = 0;
    }
    for (i = 0; i < 10; i++) {
        t->interest[1][i] = 0;
    }
    for (k = 0; k < 4; k++, words++) {
        v = *words;
        if (v != 0) {
            w = v;
            row = (u32)(u16)(w & 0xE000) >> 13;
            t->interest[row][w & 0xF] = w & 0x1FF0;
        }
    }
}

/* Says whether an enemy may act on a message of the given class. Only enemy type 1 ever refuses: classes 1 to 3 in
   action 7 or once its set is marked dead, and class 1 in action 5 too. Nothing calls it, so the name is a guess.
   File 1 only. */
s32 Enemy_CanActOnMessageClass(EnemySet *set, Thing *t, u8 cls) {
    if (t == NULL) {
        return 1;
    }
    if (cls == 0) {
        return 1;
    }
    if (cls == 1) {
        if (t->kind == 1) {
            if (t->act[0] == 7) {
                return 0;
            }
            if (set->dead & 1) {
                return 0;
            }
            if (t->act[0] == 5) {
                return 0;
            }
        }
        return 1;
    }
    if (cls == 2) {
        if (t->kind == 1) {
            if (t->act[0] == 7) {
                return 0;
            }
            if (set->dead & 1) {
                return 0;
            }
        }
        return 1;
    }
    if (cls == 3) {
        if (t->kind == 1) {
            if (t->act[0] == 7) {
                return 0;
            }
            if (set->dead & 1) {
                return 0;
            }
        }
    }
    return 1;
}

/* Checks whether this enemy can slide to the pose the other machine sent.
   Both games. */
s32 Enemy_CanSlideToSavedPose(Thing *t) {
    return gEnemyPoseChecks[t->kind](t);
}

/* Starts the slide selected for this enemy type.
   Both games. */
void Enemy_StartSlideToSavedPose(Thing *t) {
    gEnemySlideStarts[t->kind](t);
}

/* Reject a saved pose for types that do not slide.
   File 1 only. */
s32 Enemy_ZeroHandlerA(Thing *t) {
    return 0;
}

/* Do nothing for types without a slide.
   File 1 only. */
void Enemy_EmptyHandlerA(Thing *t) {
}

/* Do nothing for types without a door action.
   File 1 only. */
void Enemy_EmptyHandlerB(Thing *t) {
}

/* Starts the door action for a zombie. Other types do nothing.
   File 1 only. */
void Enemy_RunDoorAction(Thing *t) {
    gEnemyDoorActions[t->kind](t);
}

/* Return zero for types without a hit reaction here.
   File 1 only. */
s32 Enemy_ZeroHandlerB(Thing *t) {
    return 0;
}

/* Runs the hit reaction for a zombie. Other types return zero.
   File 1 only. */
s32 Enemy_DispatchHitReaction(Thing *t) {
    return gEnemyHitReactions[t->kind](t);
}

/* Ignore the action flag for types other than zombies.
   File 1 only. */
void Enemy_EmptyHandlerC(Thing *t, s32 flag) {
}

/* Passes the received flag to the zombie action. Other types ignore it.
   File 1 only. */
void Enemy_RunFlagAction(Thing *t, s32 flag) {
    gEnemyFlagActions[t->kind](t, flag);
}

/* Tells whether the enemy's interest in its target, a player, has reached 4000 (enemy type 1) or 250 (the others).
   Both games. */
s32 Enemy_IsInterestedInPlayerTarget(s32 unused, Thing *t) {
    DrawObjFull *target = t->target;
    s32 limit;

    if (target == NULL) {
        return 0;
    }
    if (target->type != 0) {
        return 0;
    }
    if (t->kind == 1) {
        limit = 4000;
    } else {
        limit = 250;
    }
    if (t->interest[0][target->kind] < limit) {
        return 0;
    }
    return 1;
}

/* Action 5 of a character or NPC: sets its status flags, on the first frame lets go of the direction it kept since the
   camera cut when this machine plays it, and runs the step from the table.
   File 1 only. */
void Actor_RunActionFive(DrawObjFull *o) {
    o->status |= 0x20000;
    o->status |= 0x2000000;
    o->unkBD0 = 0;
    o->status |= 0x200;
    o->moveFlags |= 0x4000;
    if (o->act[2] == 0) {
        o->flags |= 0x400000;
        if (is_locally_controlled_actor(o) == 1) {
            o->keepDirection = 0;
        }
    }
    D_006DD850[o->act[1]](o);
}

#ifdef VERSION_F1

/* Action 5, paired grab response 3: eases toward the licker facing angle across frame 12 and releases or knocks
   the character down.
   File 1 only. */
void Char_StepPairedGrab3(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    s32 rem;

    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_SavesActionInSet(partner)) {
            if (o->act[2] < 5) {
                o->act[2] = 5;
            }
        }
        if (cg->grabSignal == 6 && o->act[2] == 4 && !(cg->track0Frame < cg->track0End)) {
            o->act[2] = 5;
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        }
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 3;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->timer1 = 0;
        o->timer2 = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD1E0[cg->sex * 3]);
        cg->easeStartPos = *(PairedGrabVec3 *)o->pos;
        cg->easeGoalPos = *(PairedGrabVec3 *)o->pos;
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        o->act[2]++;
        Char_TakeHitByKind(o, 2);
    case 4:
        if ((rem = o->timer2) != 0) {
            interpolate_position_smooth(o->pos, cg->easeStartPos.v, cg->easeGoalPos.v, (f32)(8 - (s16)rem), 8.0f);
            o->timer2--;
        }
        if (o->timer1 != 0) {
            o->timer1--;
            o->rot[1] += cg->easeStepYaw;
            if (o->timer1 == 0) {
                o->rot[1] = Licker_GetFacingAngle(partner);
            }
        } else if (animation_event_crosses_frame_candidate_00543460(o, 0, 12.0f, 1.0f)) {
            o->timer1 = (s16)(gOptions.halfRate ? D_0023AC8C / 2.0f : D_0023AC8C);
            cg->easeStepYaw = (s16)((u16)Licker_GetFacingAngle(partner) - (u16)o->rot[1]) / o->timer1;
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 3);
        }
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2]++;
        }
        break;
    case 5:
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        or_primary_animation_track_flags_82(o);
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD1E0[cg->sex * 3 + 1]);
        break;
    case 6:
        if (cg->hp > 1 && animation_event_crosses_frame_candidate_00543460(o, 0, 21.0f, 1.0f)) {
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD1E0[cg->sex * 3 + 2]);
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 8;
        }
        break;
    case 7:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 8:
        o->act[2]++;
        set_head_node_height_by_mode(o, 0);
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
        break;
    case 9:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            cg->netStatusFlags &= ~0x40000;
            if (o->type == 1) {
                Char_DropHeldItems(o, 0);
                cg->grabLock = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 10;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
            } else {
                Char_PickEndAction(o, 10);
            }
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Action 5, paired grab response 5: blends two grab motions by horizontal distance, tracks the partner joint, and
   releases or knocks the character down.
   File 1 only. */
void Char_StepPairedGrab5(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    f32 ratio;
    Vec3 goal;
    Vec3 diff;

    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_SavesActionInSet(partner)) {
            if (o->act[2] < 5) {
                o->act[2] = 5;
            }
        }
        if (cg->grabSignal == 6 && o->act[2] == 4 && !(cg->track0Frame < cg->track0End)) {
            o->act[2] = 5;
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        }
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 5;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->timer1 = 0;
        o->timer2 = 0;
        or_primary_animation_track_flags_82(o);
        diff.x = partner->pos[0] - o->pos[0];
        diff.y = partner->pos[1] - o->pos[1];
        diff.z = partner->pos[2] - o->pos[2];
        ((PairedGrabVec3 *)&diff)->v[1] = 0.0f;
        ratio = flAbs(flvecCalcLength(&diff)) / 150.0f;
        ratio = (ratio > 1.0f) ? 1.0f : ratio;
        flvecNormalize(((PairedGrabVec3 *)&diff)->v);
        Char_BlendTwoMotions(o, &D_006DD460[cg->sex * 4], &D_006DD460[cg->sex * 4 + 1], 1.0f - ratio);
        goal.x = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[D_0023AC90]->x;
        goal.z = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[D_0023AC90]->z;
        goal.y = o->pos[1];
        interpolate_position_smooth(o->pos, o->pos, &goal.x, 1.0f, 2.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        o->act[2]++;
        advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(
            o, 1.0f, cg->blendWeight);
        goal.x = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[D_0023AC90]->x;
        goal.z = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[D_0023AC90]->z;
        goal.y = o->pos[1];
        interpolate_position_smooth(o->pos, o->pos, &goal.x, 1.0f, 2.0f);
        Char_TakeHitByKind(o, 0x10);
        break;
    case 4:
        if ((u8)advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(
                o, 1.0f, cg->blendWeight) == 2) {
            Char_TakeHitByKind(o, 0x11);
        }
        o->pos[0] = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[D_0023AC90]->x;
        o->pos[2] = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[D_0023AC90]->z;
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2]++;
        }
        break;
    case 5:
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        or_primary_animation_track_flags_82(o);
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD460[cg->sex * 4 + 2]);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 8;
        } else if (cg->hp > 1 && animation_event_crosses_frame_candidate_00543460(o, 0, 21.0f, 1.0f)) {
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD460[cg->sex * 4 + 3]);
        }
        break;
    case 7:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 8:
        o->act[2]++;
        set_head_node_height_by_mode(o, 0);
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
        break;
    case 9:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            cg->netStatusFlags &= ~0x40000;
            if (o->type == 1) {
                Char_DropHeldItems(o, 0);
                cg->grabLock = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 10;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
            } else {
                Char_PickEndAction(o, 10);
            }
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Action 5, paired grab response 6: eases into a partner-relative offset over 8 steps, turns to match the partner,
   and releases after signal 0x63.
   File 1 only. */
void Char_StepPairedGrab6(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    PairedGrabVec3 localOfs;

    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_SavesActionInSet(partner) || cg->grabSignal == 6) {
            if (o->act[2] < 5) {
                o->act[2] = 0xFF;
            }
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        }
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 6;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->timer1 = 0;
        o->timer2 = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD7B0[cg->sex * 2]);
        ((Vec3 *)&localOfs)->x = 140.0f;
        ((Vec3 *)&localOfs)->z = 0.0f;
        ((Vec3 *)&localOfs)->y = 0.0f;
        flvecApplyMat33_2(&localOfs, ((CharPairedGrabView *)partner)->mtx);
        localOfs.v[0] += ((CharPairedGrabView *)partner)->mtx[3][0];
        localOfs.v[1] += ((CharPairedGrabView *)partner)->mtx[3][1];
        localOfs.v[2] += ((CharPairedGrabView *)partner)->mtx[3][2];
        cg->easeStartPos = *(PairedGrabVec3 *)o->pos;
        cg->easeGoalPos = localOfs;
        o->timer2 = 8;
        interpolate_position_smooth(o->pos, cg->easeStartPos.v, cg->easeGoalPos.v, (f32)(8 - o->timer2), 8.0f);
        if (o->timer2 != 0) {
            o->timer2--;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        interpolate_position_smooth(o->pos, cg->easeStartPos.v, cg->easeGoalPos.v, (f32)(8 - o->timer2), 8.0f);
        if (o->timer2 != 0) {
            o->timer2--;
        }
        if (o->timer1 != 0) {
            o->timer1--;
            o->rot[1] += cg->easeStepYaw;
        } else if (animation_event_crosses_frame_candidate_00543460(o, 0, 0.0f, 1.0f)) {
            o->timer1 = (s16)(gOptions.halfRate ? D_0023AC8C / 2.0f : D_0023AC8C);
            cg->easeStepYaw = (s16)((u16)partner->rot[1] - (u16)o->rot[1]) / o->timer1;
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x18);
            o->act[2]++;
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x19);
        }
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2]++;
        }
        break;
    case 5:
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        or_primary_animation_track_flags_82(o);
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD7B0[cg->sex * 2 + 1]);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Action 5, paired grab response 7: holds the character in place through a paired grab motion and plays the release
   motion on signal 0x63.
   File 1 only. */
void Char_StepPairedGrab7(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;

    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_SavesActionInSet(partner) || cg->grabSignal == 6) {
            if (o->act[2] < 5) {
                o->act[2] = 0xFF;
            }
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        }
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 7;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->timer1 = 0;
        o->timer2 = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD440[cg->sex * 2]);
        activate_actor_animation_track_banks(o);
        Char_TakeHitByKind(o, 14);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 14);
            o->act[2]++;
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 15);
        }
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2] = 6;
        }
        break;
    case 5:
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        or_primary_animation_track_flags_82(o);
        o->act[2] = 6;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 7:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD440[cg->sex * 2 + 1]);
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Action 5, paired grab response 8: eases the character opposite the partner yaw and finishes with either the
   release or escape motion.
   File 1 only. */
void Char_StepPairedGrab8(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    f32 total;

    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_SavesActionInSet(partner) || cg->grabSignal == 6) {
            if (o->act[2] < 5) {
                o->act[2] = 5;
            }
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        }
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 8;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->timer1 = 0;
        o->timer2 = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD410[cg->sex * 3]);
        activate_actor_animation_track_banks(o);
        cg->easeGoalPos = *(PairedGrabVec3 *)o->pos;
        cg->easeGoalYaw = partner->rot[1] + 0x8000;
        cg->easeStartPos = *(PairedGrabVec3 *)o->pos;
        cg->easeStepYaw = o->rot[1];
        o->timer3 = (s16)(gOptions.halfRate ? 5.0f : 10.0f);
        break;
    case 3:
        if (o->timer3 != 0) {
            total = gOptions.halfRate ? 5.0f : 10.0f;
            o->timer3--;
            interpolate_position_smooth(o->pos, cg->easeStartPos.v, cg->easeGoalPos.v, total - (f32)o->timer3, total);
            Angle_Ease(&o->rot[1], &cg->easeStepYaw, &cg->easeGoalYaw, total - (f32)o->timer3, total);
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
            if (o->timer3 == 0) {
                *(PairedGrabVec3 *)o->pos = cg->easeGoalPos;
                o->rot[1] = cg->easeGoalYaw;
            }
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 12);
            o->act[2]++;
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 13);
        }
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2]++;
        }
        break;
    case 5:
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        or_primary_animation_track_flags_82(o);
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD410[cg->sex * 3 + 1]);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 10:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        ((CharPairedGrabView *)partner)->grabSignal = 5;
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD410[cg->sex * 3 + 2]);
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Action 5, paired grab response 11: advances through two 0x62 stages at the partner yaw before finishing or
   releasing on signal 0x63.
   File 1 only. */
void Char_StepPairedGrab11(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];

    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_SavesActionInSet(partner) || cg->grabSignal == 6) {
            switch (o->act[2]) {
            case 0:
            case 1:
            case 2:
                o->act[2] = 0xFF;
                break;
            case 3:
                if (cg->grabSignal != 0x63) {
                    o->act[2] = 0xFF;
                }
                break;
            }
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        o->timer0 = 0;
        partner = Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (partner == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        cg->grabPartner = partner;
        cg->grabEnemySet = ((CharPairedGrabView *)partner)->charId;
        ((CharPairedGrabView *)partner)->grabActive = 1;
        ((CharPairedGrabView *)partner)->grabSignal = 1;
        ((CharPairedGrabView *)partner)->grabEnemySet = o->kind;
        ((CharPairedGrabView *)partner)->grabPartner = o;
        ((CharPairedGrabView *)partner)->grabResponseKind = 11;
        ((CharPairedGrabView *)partner)->partnerOfs.v[0] = 0.0f;
        ((CharPairedGrabView *)partner)->partnerOfs.v[1] = 0.0f;
        ((CharPairedGrabView *)partner)->partnerOfs.v[2] = 0.0f;
        o->rot[1] = partner->rot[1];
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD530[cg->sex * 6]);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (cg->grabSignal == 0x62) {
            cg->grabSignal = 0;
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD530[cg->sex * 6 + 1]);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (cg->grabSignal == 0x62) {
            cg->grabSignal = 0;
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD530[cg->sex * 6 + 2]);
            activate_actor_animation_track_banks(o);
            Char_TakeHitByKind(o, 0x14);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            Char_TakeHitByKind(o, 0x15);
        }
        if (cg->hp < 2) {
            o->act[2] = 8;
        } else if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2]++;
        }
        break;
    case 4:
        o->act[2]++;
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 8.0f, &D_006DD530[cg->sex * 6 + 4]);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 6:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 8.0f, &D_006DD530[cg->sex * 6 + 5]);
        ((CharPairedGrabView *)partner)->grabSignal = 5;
        break;
    case 7:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 8:
        o->act[2]++;
        cg->hp = 0;
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD530[cg->sex * 6 + 3]);
        break;
    case 9:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            cg->netStatusFlags &= ~0x40000;
            if (o->type == 1) {
                Char_DropHeldItems(o, 0);
                cg->grabLock = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 10;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
            } else {
                Char_PickEndAction(o, 10);
            }
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (partner != NULL) {
        ((CharPairedGrabView *)partner)->partnerOfs = ((CharPairedGrabView *)o)->grabExportOfs;
    }
}

/* Action 5, paired grab response 12: faces the partner across one 0x62 stage before finishing or releasing on
   signal 0x63.
   File 1 only. */
void Char_StepPairedGrab12(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];

    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_SavesActionInSet(partner) || cg->grabSignal == 6) {
            switch (o->act[2]) {
            case 0:
            case 1:
                o->act[2] = 0xFF;
                break;
            case 2:
            case 3:
                if (cg->grabSignal != 0x63) {
                    o->act[2] = 0xFF;
                }
                break;
            }
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        o->timer0 = 0;
        partner = Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (partner == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        cg->grabPartner = partner;
        cg->grabEnemySet = ((CharPairedGrabView *)partner)->charId;
        ((CharPairedGrabView *)partner)->grabActive = 1;
        ((CharPairedGrabView *)partner)->grabSignal = 1;
        ((CharPairedGrabView *)partner)->grabEnemySet = o->kind;
        ((CharPairedGrabView *)partner)->grabPartner = o;
        ((CharPairedGrabView *)partner)->grabResponseKind = 12;
        ((CharPairedGrabView *)partner)->partnerOfs.v[0] = 0.0f;
        ((CharPairedGrabView *)partner)->partnerOfs.v[1] = 0.0f;
        ((CharPairedGrabView *)partner)->partnerOfs.v[2] = 0.0f;
        o->rot[1] = partner->rot[1] + 0x8000;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD590[cg->sex * 5]);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (cg->grabSignal == 0x62) {
            cg->grabSignal = 0;
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD590[cg->sex * 5 + 1]);
            activate_actor_animation_track_banks(o);
            Char_TakeHitByKind(o, 0x16);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x17);
        }
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2] = 7;
        }
        break;
    case 3:
        o->act[2]++;
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -8.0f, &D_006DD590[cg->sex * 5 + 3]);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 5:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -8.0f, &D_006DD590[cg->sex * 5 + 4]);
        ((CharPairedGrabView *)partner)->grabSignal = 5;
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 7:
        o->act[2]++;
        cg->hp = 0;
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD590[cg->sex * 5 + 2]);
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            cg->netStatusFlags &= ~0x40000;
            if (o->type == 1) {
                Char_DropHeldItems(o, 0);
                cg->grabLock = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 10;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
            } else {
                Char_PickEndAction(o, 10);
            }
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (partner != NULL) {
        ((CharPairedGrabView *)partner)->partnerOfs = ((CharPairedGrabView *)o)->grabExportOfs;
    }
}

/* Action 5, paired grab response 17: holds the character at an elevated yaw offset from the partner until signal
   0x63 drops them to the floor.
   File 1 only. */
void Char_StepPairedGrab17(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 floorKind = 0;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    PairedGrabVec3 localOfs;
    f32 floorY;

    cg->moveFlags |= 0x1F;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_SavesActionInSet(partner) || cg->grabSignal == 6) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 0x11;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD4A0[cg->sex * 2]);
        o->rot[1] = partner->rot[1];
        localOfs.v[0] = -47.0f;
        localOfs.v[2] = 192.0f;
        localOfs.v[1] = D_00239DD0;
        transform_local_offset_by_actor_yaw((DrawObjFull *)partner, o->pos, localOfs.v);
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        o->act[2]++;
        Char_TakeHitByKind(o, 0x1E);
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x1F);
        }
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2] = 6;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD4A0[cg->sex * 2 + 1]);
            o->rot[1] = partner->rot[1];
            localOfs.v[0] = -47.0f;
            localOfs.v[2] = 192.0f;
            localOfs.v[1] = D_00239DD0;
            transform_local_offset_by_actor_yaw((DrawObjFull *)partner, o->pos, localOfs.v);
        }
        break;
    case 5:
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD4A0[cg->sex * 2 + 1]);
        o->rot[1] = partner->rot[1];
        localOfs.v[0] = -47.0f;
        localOfs.v[2] = 192.0f;
        localOfs.v[1] = D_00239DD0;
        transform_local_offset_by_actor_yaw((DrawObjFull *)partner, o->pos, localOfs.v);
        break;
    case 6:
        floorY = Coll_GetFloorHeight(o->pos, &floorKind, 3);
        if (floorKind == 3 && o->pos[1] <= floorY) {
            o->act[2]++;
        } else {
            tick_actor_animation_tracks_candidate(o, 1.0f);
        }
        break;
    case 7:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1048, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            cg->netStatusFlags |= 0x120;
            Char_DropHeldItems(o, 0);
            cg->grabLock = 0xA0;
            o->act[0] = 4;
            o->act[1] = 6;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            cg->netStatusFlags |= 0x1000;
            serialize_actor_state_message_candidate(o, 1);
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Action 5, paired grab response 18: aligns to partner joint 29 while facing opposite, then recoils downward and
   knocks the character down.
   File 1 only. */
void Char_StepPairedGrab18(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    f32 ratio;
    Vec3 goal;
    Vec3 diff;
    f32 stepY;
    s16 goalYaw;

    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_SavesActionInSet(partner)) {
            if (o->act[2] < 5) {
                o->act[2] = 5;
            }
        }
        if (cg->grabSignal == 6 && o->act[2] == 4 && !(cg->track0Frame < cg->track0End)) {
            o->act[2] = 5;
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        }
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 0x12;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->timer1 = 0;
        or_primary_animation_track_flags_82(o);
        diff.x = partner->pos[0] - o->pos[0];
        diff.y = partner->pos[1] - o->pos[1];
        diff.z = partner->pos[2] - o->pos[2];
        ((PairedGrabVec3 *)&diff)->v[1] = 0.0f;
        ratio = flAbs(flvecCalcLength(&diff)) / 150.0f;
        ratio = (ratio > 1.0f) ? 1.0f : ratio;
        flvecNormalize(((PairedGrabVec3 *)&diff)->v);
        Char_BlendTwoMotions(o, &D_006DD5E0[cg->sex * 3], &D_006DD5E0[cg->sex * 3 + 1], 1.0f - ratio);
        activate_actor_animation_track_banks(o);
        goal.x = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[29]->x;
        goal.z = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[29]->z;
        goal.y = o->pos[1];
        interpolate_position_smooth(o->pos, o->pos, &goal.x, 1.0f, 2.0f);
        goalYaw = partner->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &goalYaw, 1.0f, 2.0f);
        break;
    case 3:
        o->act[2]++;
        advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(
            o, 1.0f, cg->blendWeight);
        Char_TakeHitByKind(o, 0x22);
        goal.x = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[29]->x;
        goal.z = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[29]->z;
        goal.y = o->pos[1];
        interpolate_position_smooth(o->pos, o->pos, &goal.x, 1.0f, 2.0f);
        goalYaw = partner->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &goalYaw, 1.0f, 2.0f);
        break;
    case 4:
        if ((u8)advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(
                o, 1.0f, cg->blendWeight) == 2) {
            Char_TakeHitByKind(o, 0x23);
        }
        o->pos[0] = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[29]->x;
        o->pos[2] = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[29]->z;
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2]++;
        }
        goalYaw = partner->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &goalYaw, 1.0f, 2.0f);
        break;
    case 5:
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        or_primary_animation_track_flags_82(o);
        o->act[2]++;
        o->rot[1] = partner->rot[1] + 0x8000;
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD5E0[cg->sex * 3 + 2]);
        ((CharPairedGrabView *)o)->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)o, 0xCB, 0);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 7:
        o->act[2]++;
        Char_StartMotion(o, 0x1042, 0.0f, 10.0f);
        ((CharPairedGrabView *)o)->contactFlags |= 1;
        o->timer0 = gOptions.halfRate ? 20 : 40;
        ((CharPairedGrabView *)o)->recoilY = -16.0f;
        stepY = ((CharPairedGrabView *)o)->recoilY / (f32)o->timer0;
        ((CharPairedGrabView *)o)->recoilStepY = stepY;
        ((CharPairedGrabView *)o)->recoilY -= stepY;
        ((CharPairedGrabView *)o)->recoilCurY = ((CharPairedGrabView *)o)->recoilY;
        o->timer0--;
        cg->hurtFlags |= 1;
        ((CharPairedGrabView *)o)->grabFxTimer = 0;
        ((CharPairedGrabView *)o)->grabFxRate = 1.0f / (gOptions.halfRate ? cg->track0Speed / 2.0f : cg->track0Speed);
        spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        if (o->timer0 != 0) {
            cg->recoilY -= (--o->timer0 != 0) ? cg->recoilStepY : cg->recoilY;
            ((CharPairedGrabView *)o)->recoilCurY = ((CharPairedGrabView *)o)->recoilY;
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        Char_KnockDown(o);
        break;
    }
}

/* Action 5, paired grab response 19: holds the character at a partner-relative offset and drops them to the floor
   into action 4.
   File 1 only. */
void Char_StepPairedGrab19(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 floorKind = 0;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    PairedGrabVec3 localOfs;
    f32 floorY;

    cg->moveFlags |= 0x1F;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_SavesActionInSet(partner) || cg->grabSignal == 6) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        }
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 0x13;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD4C0[cg->sex * 2]);
        o->rot[1] = partner->rot[1];
        localOfs.v[0] = -20.0f;
        localOfs.v[2] = 209.0f;
        localOfs.v[1] = D_0023AC94;
        transform_local_offset_by_actor_yaw((DrawObjFull *)partner, o->pos, localOfs.v);
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        o->act[2]++;
        Char_TakeHitByKind(o, 0x20);
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x21);
        }
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2] = 6;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD4C0[cg->sex * 2 + 1]);
            o->rot[1] = partner->rot[1];
            localOfs.v[0] = -35.0f;
            localOfs.v[1] = 128.0f;
            localOfs.v[2] = 211.0f;
            transform_local_offset_by_actor_yaw((DrawObjFull *)partner, o->pos, localOfs.v);
        }
        break;
    case 5:
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD4C0[cg->sex * 2 + 1]);
        o->rot[1] = partner->rot[1];
        localOfs.v[0] = -35.0f;
        localOfs.v[1] = 128.0f;
        localOfs.v[2] = 211.0f;
        transform_local_offset_by_actor_yaw((DrawObjFull *)partner, o->pos, localOfs.v);
        break;
    case 6:
        floorY = Coll_GetFloorHeight(o->pos, &floorKind, 3);
        if (floorKind == 3 && o->pos[1] <= floorY) {
            o->act[2]++;
        } else {
            tick_actor_animation_tracks_candidate(o, 1.0f);
        }
        break;
    case 7:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1048, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            cg->netStatusFlags |= 0x120;
            Char_DropHeldItems(o, 0);
            cg->grabLock = 0xA0;
            o->act[0] = 4;
            o->act[1] = 4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        Coll_GetFloorHeight(o->pos, &floorKind, 3);
        if (floorKind == 3) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    }
}

/* Action 5, paired grab response 21: runs a paired grab motion at the partner yaw and picks the release step from
   the floor kind.
   File 1 only. */
void Char_StepPairedGrab21(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 floorKind = 0;
    u8 prevStep = o->act[2];

    cg->moveFlags |= 0x1F;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        partner = (Thing *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (partner == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        }
        cg->grabPartner = partner;
        cg->grabEnemySet = ((CharPairedGrabView *)partner)->charId;
        ((CharPairedGrabView *)partner)->grabActive = 1;
        ((CharPairedGrabView *)partner)->grabSignal = 1;
        ((CharPairedGrabView *)partner)->grabEnemySet = o->kind;
        ((CharPairedGrabView *)partner)->grabPartner = o;
        ((CharPairedGrabView *)partner)->grabResponseKind = 0x15;
        o->rot[1] = partner->rot[1];
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD610[cg->sex * 2]);
        o->rot[1] = partner->rot[1];
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        o->act[2]++;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 5:
        o->act[2]++;
        o->pos[1] = cg->floorY - 160.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -32.0f, &D_006DD610[cg->sex * 2 + 1]);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        Coll_GetFloorHeight(o->pos, &floorKind, 3);
        if (floorKind == 3) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    }
}

/* Action 5, paired grab response 23: chooses the front or back paired grab motion and offset, eases into place, and
   releases on signal 0x63.
   File 1 only. */
void Char_StepPairedGrab23(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    PairedGrabVec3 localOfs;

    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_SavesActionInSet(partner) || cg->grabSignal == 6) {
            if (o->act[2] < 5) {
                o->act[2] = 0xFF;
            }
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        }
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 0x17;
        o->act[3] = Char_IsInFrontOf(o, (DrawObjFull *)grabber, 0) != 0;
        grabber->grabDir = o->act[3];
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->timer1 = 0;
        o->timer2 = 0;
        or_primary_animation_track_flags_82(o);
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD830[cg->sex * 2 + 1]);
        } else {
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD830[cg->sex * 2]);
        }
        localOfs = *(PairedGrabVec3 *)&D_006DD910[o->act[3] & 1];
        flvecApplyMat33_2(localOfs.v, ((CharPairedGrabView *)partner)->mtx);
        localOfs.v[0] += ((CharPairedGrabView *)partner)->mtx[3][0];
        localOfs.v[1] += ((CharPairedGrabView *)partner)->mtx[3][1];
        localOfs.v[2] += ((CharPairedGrabView *)partner)->mtx[3][2];
        cg->easeStartPos = *(PairedGrabVec3 *)o->pos;
        cg->easeGoalPos = localOfs;
        o->timer2 = 8;
        interpolate_position_smooth(o->pos, cg->easeStartPos.v, cg->easeGoalPos.v, (f32)(8 - o->timer2), 8.0f);
        if (o->timer2 != 0) {
            o->timer2--;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        interpolate_position_smooth(o->pos, cg->easeStartPos.v, cg->easeGoalPos.v, (f32)(8 - o->timer2), 8.0f);
        if (o->timer2 != 0) {
            o->timer2--;
        }
        if (o->timer1 != 0) {
            o->timer1--;
            o->rot[1] += cg->easeStepYaw;
        } else if (animation_event_crosses_frame_candidate_00543460(o, 0, 0.0f, 1.0f)) {
            o->timer1 = (s16)(gOptions.halfRate ? D_0023AC8C / 2.0f : D_0023AC8C);
            if (o->act[3] == 0) {
                cg->easeStepYaw = (s16)((u16)(partner->rot[1] + 0x8000) - (u16)o->rot[1]) / o->timer1;
            } else {
                cg->easeStepYaw = (s16)((u16)partner->rot[1] - (u16)o->rot[1]) / o->timer1;
            }
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x28);
            o->act[2]++;
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x29);
        }
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2]++;
        }
        break;
    case 5:
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        or_primary_animation_track_flags_82(o);
        o->act[2] = 0xFF;
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Action 5, paired grab response 26: places the character 160 units below prevPos height at the partner back and
   releases by floor kind.
   File 1 only. */
void Char_StepPairedGrab26(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 floorKind = 0;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;

    cg->moveFlags |= 0x1F;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_SavesActionInSet(partner) || cg->grabSignal == 6) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 0x1A;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1010, 0.0f, 2.0f);
        break;
    case 2:
        cg->active1 = 0;
        if (cg->grabSignal == 0x62) {
            o->act[2]++;
            cg->active1 = 1;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 2.0f / (gOptions.halfRate ? 1.0f : 2.0f), 0.0f, &D_006DD6F0[cg->sex * 2 + 1]);
            *(PairedGrabVec3 *)o->pos = *(PairedGrabVec3 *)partner->pos;
            o->rot[1] = partner->rot[1];
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            cg->active1 = 0;
            cg->hp = 0;
            cg->netStatusFlags |= 0x120;
            Char_DropHeldItems(o, 0);
            cg->grabLock = 0xA0;
            o->act[0] = 4;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            cg->netStatusFlags |= 0x1000;
            serialize_actor_state_message_candidate(o, 1);
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
        } else {
            *(PairedGrabVec3 *)o->pos = *(PairedGrabVec3 *)partner->pos;
            o->rot[1] = partner->rot[1];
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        Coll_GetFloorHeight(o->pos, &floorKind, 3);
        if (floorKind == 3) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    }
}

#endif

#ifdef VERSION_F1
/* Keeps the four highest player and NPC interest scores on an enemy and packs their slot and kind bits.
   File 1 only. */
void Enemy_PackInterestRows(Thing *t, u16 *out) {
    EnemyRankInterestView *e = (EnemyRankInterestView *)t;
    u16 score[4];
    u16 group[4];
    u16 slot[4];
    s16 i;
    s16 j;
    s16 k;

    for (i = 0; i < 4; i++) {
        score[i] = 0;
        group[i] = 0;
        slot[i] = 0;
    }
    if (e->playerSight != 0) {
        for (i = 0; i < 4; i++) {
            if (e->interest[0][i] != 0) {
                for (j = 0; j < 4; j++) {
                    if (score[j] <= e->interest[0][i]) {
                        for (k = 3; k > j; k--) {
                            score[k] = score[k - 1];
                            group[k] = group[k - 1];
                            slot[k] = slot[k - 1];
                        }
                        score[j] = e->interest[0][i];
                        group[j] = 0;
                        slot[j] = i;
                        break;
                    }
                }
            }
        }
    }
    if (e->npcSight != 0) {
        for (i = 0; i < 10; i++) {
            if (e->interest[1][i] != 0) {
                for (j = 0; j < 4; j++) {
                    if (score[j] <= e->interest[1][i]) {
                        for (k = 3; k > j; k--) {
                            score[k] = score[k - 1];
                            group[k] = group[k - 1];
                            slot[k] = slot[k - 1];
                        }
                        score[j] = e->interest[1][i];
                        group[j] = 1;
                        slot[j] = i;
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < 10; i++) {
        e->interest[0][i] = 0;
        e->interest[1][i] = 0;
    }
    for (i = 0; i < 4; i++) {
        if (score[i] != 0) {
            e->interest[group[i]][slot[i]] = (u16)(score[i] & 0xFFFF) & 0x1FF0;
            score[i] &= 0x1FF0;
            score[i] |= slot[i];
            group[i] <<= 13;
            score[i] |= group[i];
            *out = score[i];
        }
        out++;
    }
}


/* Action 5, paired grab step 2: faces the grabber through signal 0x62, takes hits 8 and 9, and releases on 0x63.
   File 1 only. */
void Char_StepPairedGrab2(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];

    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_SavesActionInSet(partner) || cg->grabSignal == 6) {
            switch (o->act[2]) {
            case 11:
                break;
            default:
                o->act[2] = 0xFF;
                break;
            }
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        partner = Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (partner == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        cg->grabPartner = partner;
        cg->grabEnemySet = ((CharPairedGrabView *)partner)->charId;
        ((CharPairedGrabView *)partner)->grabActive = 1;
        ((CharPairedGrabView *)partner)->grabSignal = 1;
        ((CharPairedGrabView *)partner)->grabEnemySet = o->kind;
        ((CharPairedGrabView *)partner)->grabPartner = o;
        ((CharPairedGrabView *)partner)->partnerOfs.v[0] = 0.0f;
        ((CharPairedGrabView *)partner)->partnerOfs.v[1] = 0.0f;
        ((CharPairedGrabView *)partner)->partnerOfs.v[2] = 0.0f;
        o->act[3] = Char_IsInFrontOf(o, (DrawObjFull *)partner, 0) != 0;
        o->rot[1] = func_00346C50(o->pos, partner->pos);
        ((CharPairedGrabView *)partner)->grabDir = o->act[3];
        ((CharPairedGrabView *)partner)->grabResponseKind = 2;
        o->timer0 = gOptions.halfRate ? 30 : 60;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        o->rot[1] = func_00346C50(o->pos, partner->pos);
        if (cg->grabSignal == 0x62) {
            o->act[2]++;
            cg->grabSignal = 0;
            Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD340[cg->sex * 5]);
            activate_actor_animation_track_banks(o);
        } else {
            tick_actor_animation_tracks_candidate(o, 1.0f);
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
        }
        break;
    case 2:
        o->rot[1] = func_00346C50(o->pos, partner->pos);
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD340[cg->sex * 5 + 1]);
        activate_actor_animation_track_banks(o);
        break;
    case 4:
        o->act[2]++;
        Char_TakeHitByKind(o, 8);
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 5:
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2] = 10;
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 9);
        }
        break;
    case 10:
        o->act[2]++;
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD340[cg->sex * 5 + 3]);
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 15.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (partner != NULL) {
        ((CharPairedGrabView *)partner)->partnerOfs = cg->grabExportOfs;
    }
}

/* Action 5, Neptune shark grab: turns toward the shark, eases along its jaw bone, and releases or dies.
   File 1 only. */
void Char_HeldByNeptune(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];

    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_SavesActionInSet(partner) || cg->grabSignal == 6) {
            switch (o->act[2]) {
            case 0:
            case 1:
                o->act[2] = 0xFF;
                break;
            case 3:
            case 4:
                if (cg->grabSignal != 0x63) {
                    Char_KnockDown(o);
                    return;
                }
                break;
            }
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        o->timer1 = gOptions.halfRate ? 5 : 10;
        cg->easeStepYaw = (s16)((u16)(partner->rot[1] + 0x8000) - (u16)o->rot[1]) / o->timer1;
        partner = Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (partner == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        cg->grabPartner = partner;
        cg->grabEnemySet = ((CharPairedGrabView *)partner)->charId;
        ((CharPairedGrabView *)partner)->grabActive = 1;
        ((CharPairedGrabView *)partner)->grabSignal = 1;
        ((CharPairedGrabView *)partner)->grabEnemySet = o->kind;
        ((CharPairedGrabView *)partner)->grabPartner = o;
        ((CharPairedGrabView *)partner)->grabResponseKind = 4;
        ((CharPairedGrabView *)partner)->partnerOfs.v[0] = 0.0f;
        ((CharPairedGrabView *)partner)->partnerOfs.v[1] = 0.0f;
        ((CharPairedGrabView *)partner)->partnerOfs.v[2] = 0.0f;
        o->timer2 = gOptions.halfRate ? 8 : 16;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        if (o->timer2-- == 0) {
            o->act[2]++;
            o->rot[1] = partner->rot[1] + 0x8000;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD4E0[cg->sex * 5]);
        } else if (o->timer1 != 0) {
            o->timer1--;
            o->rot[1] += cg->easeStepYaw;
            if (o->timer1 == 0) {
                o->rot[1] = partner->rot[1] + 0x8000;
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (cg->grabSignal == 0x62 || (o->motionTracks[0].event & 0x40)) {
            cg->grabSignal = 0;
            o->act[2]++;
            o->timer0 = 0;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD4E0[cg->sex * 5 + 1]);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x12);
            o->act[2]++;
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x13);
        }
        if (o->hp < 2) {
            o->act[2] = 9;
        } else if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2]++;
        }
        break;
    case 5:
        o->act[2]++;
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -8.0f, &D_006DD4E0[cg->sex * 5 + 3]);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 7:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -8.0f, &D_006DD4E0[cg->sex * 5 + 4]);
        ((CharPairedGrabView *)partner)->grabSignal = 5;
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 9:
        o->act[2]++;
        cg->hp = 0;
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD4E0[cg->sex * 5 + 2]);
        break;
    case 10:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            cg->netStatusFlags &= ~0x40000;
            if (o->type == 1) {
                Char_DropHeldItems(o, 0);
                cg->grabLock = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 10;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
            } else {
                Char_PickEndAction(o, 10);
            }
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (partner != NULL) {
        ((CharPairedGrabView *)partner)->partnerOfs = ((CharPairedGrabView *)o)->grabExportOfs;
    }
}


/* Action 5, pattern bite grab: steps through D_006DD1C0 bite motions and releases on signal 0x63.
   File 1 only. */
void Char_BittenByPattern(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];

    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_SavesActionInSet(partner) || cg->grabSignal == 6) {
            switch (o->act[2]) {
            case 1:
                if (is_session_offline() == 1) {
                    o->act[2] = 0xFF;
                }
                break;
            case 11:
                break;
            default:
                o->act[2] = 0xFF;
                break;
            }
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            if (o->act[2] > 1) {
                o->act[2] = 0xFF;
            }
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        partner = Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (partner == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        cg->grabPartner = partner;
        cg->grabEnemySet = ((CharPairedGrabView *)partner)->charId;
        ((CharPairedGrabView *)partner)->grabActive = 1;
        ((CharPairedGrabView *)partner)->grabSignal = 1;
        ((CharPairedGrabView *)partner)->grabEnemySet = o->kind;
        ((CharPairedGrabView *)partner)->grabPartner = o;
        ((CharPairedGrabView *)partner)->partnerOfs.v[0] = 0.0f;
        ((CharPairedGrabView *)partner)->partnerOfs.v[1] = 0.0f;
        ((CharPairedGrabView *)partner)->partnerOfs.v[2] = 0.0f;
        o->act[3] = Char_IsInFrontOf(o, (DrawObjFull *)partner, 0) != 0;
        o->rot[1] = func_00346C50(o->pos, partner->pos) + (o->act[3] ? 0x8000 : 0);
        ((CharPairedGrabView *)partner)->grabDir = o->act[3];
        ((CharPairedGrabView *)partner)->grabResponseKind = 0x14;
        o->timer0 = gOptions.halfRate ? 30 : 60;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        o->rot[1] = func_00346C50(o->pos, partner->pos) + (o->act[3] ? 0x8000 : 0);
        if (o->timer0 == 0) {
            o->act[2] = 0xFF;
            break;
        }
        o->timer0--;
        if (cg->grabSignal == 0x62) {
            o->act[2]++;
            cg->grabSignal = 0;
            if (o->act[3] == 0) {
                Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD710[cg->sex * 5]);
            } else {
                Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD760[cg->sex * 5]);
            }
            activate_actor_animation_track_banks(o);
        } else {
            tick_actor_animation_tracks_candidate(o, 1.0f);
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
        }
        break;
    case 2:
        o->rot[1] = func_00346C50(o->pos, partner->pos) + (o->act[3] ? 0x8000 : 0);
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            o->timer1 = D_006DD1C0[0];
            o->timer2 = 1;
        }
        break;
    case 3:
    case 5:
        o->act[2]++;
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD710[(D_006DD1C0[o->timer2] ? 2 : 1) + cg->sex * 5]);
        } else {
            Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD760[(D_006DD1C0[o->timer2] ? 2 : 1) + cg->sex * 5]);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 4:
        o->act[2] = 6;
        Char_TakeHitByKind(o, o->act[3] ? 0x26 : 0x24);
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->timer2++;
            o->act[2] = 5;
            Char_TakeHitByKind(o, o->act[3] ? 0x27 : 0x25);
        }
        if (o->hp < 2) {
            o->act[2] = 10;
        }
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2] = 10;
        }
        if (is_session_submode_1_or_2() == 1) {
            switch (o->act[2]) {
            case 10:
                if (o->type == 1) {
                    cg->netStatusFlags |= 0x10000000;
                    serialize_actor_state_message_candidate(o, 1);
                    cg->netStatusFlags &= ~0x10000000;
                } else {
                    serialize_actor_state_message_candidate(o, 1);
                }
                break;
            }
        }
        break;
    case 10:
        o->act[2]++;
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD710[cg->sex * 5 + 3]);
        } else {
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD760[cg->sex * 5 + 3]);
        }
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 15.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (partner != NULL) {
        ((CharPairedGrabView *)partner)->partnerOfs = ((CharPairedGrabView *)o)->grabExportOfs;
    }
}


/* Action 5, dog pin grab: plays front or back pin motions and escapes, kicks off, or dies.
   File 1 only. */
void Char_HeldByDog(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    s32 bad;
    CharPairedGrabView *grabber;

    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        bad = 0;
        if (partner == NULL) {
            bad = 1;
        } else {
            if (partner->active == 0) {
                bad = 1;
            }
            if (!Enemy_SavesActionInSet(partner) || cg->grabSignal == 6) {
                bad = 1;
            }
            if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind && o->act[2] > 1) {
                bad = 1;
            }
        }
        if (bad) {
            switch (o->act[2]) {
            case 2:
                o->act[2] = 0xFF;
                break;
            case 4:
                if ((cg->sex == 0 && o->motionTracks[0].motion == 1) ||
                    (cg->sex == 1 && o->motionTracks[0].motion == 0x33)) {
                    o->act[0] = 3;
                    o->act[1] = 0x10;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                    serialize_actor_state_message_candidate(o, 1);
                    return;
                }
                break;
            }
        }
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        }
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 10;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->timer1 = 0;
        o->timer2 = 0;
        or_primary_animation_track_flags_82(o);
        o->act[3] = Char_IsInFrontOf(o, (DrawObjFull *)partner, 0) != 0;
        o->rot[1] = partner->rot[1] + (o->act[3] ? 0 : 0x8000);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD7D0[(u8)(o->act[3] ? 5 : 0) + cg->sex * 6]);
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            if (o->act[3] == 0) {
                Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD7D0[cg->sex * 6 + 1]);
            } else {
                o->rot[1] += 0x8000;
                Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD7D0[cg->sex * 6 + 1]);
            }
            activate_actor_animation_track_banks(o);
            o->act[2]++;
            Char_TakeHitByKind(o, 0x1A);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x1B);
        }
        if (o->hp == 1) {
            cg->grabSignal = 0;
            o->act[2] = 9;
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD7D0[cg->sex * 6 + 3]);
        } else if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2]++;
        }
        break;
    case 5:
        if (partner != NULL) {
            ((CharPairedGrabView *)partner)->grabSignal = 4;
        }
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD7D0[cg->sex * 6 + 2]);
        o->act[2]++;
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 7:
        o->act[2]++;
        if (partner != NULL) {
            ((CharPairedGrabView *)partner)->grabSignal = 5;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD7D0[cg->sex * 6 + 4]);
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 9:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 10:
        cg->netStatusFlags &= ~0x40000;
        o->hp = 0;
        if (o->type == 1) {
            Char_DropHeldItems(o, 0);
            cg->grabLock = 0xA0;
            o->act[0] = 4;
            o->act[1] = 0;
            o->act[2] = 10;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
        } else {
            Char_PickEndAction(o, 10);
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}


#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
extern f32 D_00239CD0;
#define JAWS_FLOOR_STEP D_00239CD0
#else
#define JAWS_FLOOR_STEP 0.1f
#endif

/* Action 5, Gamma Hunter jaws grab: pulls the character into the jaws and swallows or drops them.
   File 1 only. */
void Char_HeldInJaws(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 floorKind = 0;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    s16 goalYaw;
    Vec3 ofsA;
    Vec3 ofsB;
    f32 floorY;

    cg->moveFlags |= 0x1F;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            switch (o->act[2]) {
            case 0:
            case 1:
            case 2:
            case 3:
                o->act[2] = 0xFF;
                break;
            case 4:
                o->act[2] = 5;
                break;
            }
        }
        if (!Enemy_SavesActionInSet(partner) || cg->grabSignal == 6) {
            switch (o->act[2]) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                o->act[2] = 5;
                break;
            }
        }
    }
    if (o->act[2] >= 5) {
        cg->moveFlags &= ~1;
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        }
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 0x18;
        goalYaw = ((Thing *)grabber)->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &goalYaw, 1.0f, 2.0f);
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD630[cg->sex * 6]);
        goalYaw = partner->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &goalYaw, 1.0f, 2.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        goalYaw = partner->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &goalYaw, 1.0f, 2.0f);
        break;
    case 3:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -8.0f, &D_006DD630[cg->sex * 6 + 1]);
        activate_actor_animation_track_banks(o);
        o->rot[1] = partner->rot[1] + 0x8000;
        ofsA = D_006DD8C8;
        flvecApplyMat33_2(&ofsA.x, ((GrabModelBones *)partner->model)->bones[19]->world);
        o->pos[0] = ofsA.x + ((GrabModelBones *)partner->model)->bones[19]->world[3][0];
        o->pos[1] = ofsA.y + ((GrabModelBones *)partner->model)->bones[19]->world[3][1];
        o->pos[2] = ofsA.z + ((GrabModelBones *)partner->model)->bones[19]->world[3][2];
        o->pos[0] -= ((GrabModelBones *)o->model)->bones[2]->local[3][0];
        o->pos[1] -= ((GrabModelBones *)o->model)->bones[2]->local[3][1];
        o->pos[2] -= ((GrabModelBones *)o->model)->bones[2]->local[3][2];
        Char_TakeHitByKind(o, 0x2A);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x2B);
        }
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2] = 10;
        } else {
            ofsB = D_006DD8D8;
            flvecApplyMat33_2(&ofsB.x, ((GrabModelBones *)partner->model)->bones[19]->world);
            o->pos[0] = ofsB.x + ((GrabModelBones *)partner->model)->bones[19]->world[3][0];
            o->pos[1] = ofsB.y + ((GrabModelBones *)partner->model)->bones[19]->world[3][1];
            o->pos[2] = ofsB.z + ((GrabModelBones *)partner->model)->bones[19]->world[3][2];
            o->pos[0] -= ((GrabModelBones *)o->model)->bones[2]->local[3][0];
            o->pos[1] -= ((GrabModelBones *)o->model)->bones[2]->local[3][1];
            o->pos[2] -= ((GrabModelBones *)o->model)->bones[2]->local[3][2];
        }
        break;
    case 5:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD630[cg->sex * 6 + 3]);
        activate_actor_animation_track_banks(o);
        if (partner != NULL) {
            ((CharPairedGrabView *)partner)->grabSignal = 4;
            o->rot[1] = partner->rot[1] + 0x8000;
        }
        break;
    case 6:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        floorKind = 0;
        if (o->inWater != 0) {
            floorY = Coll_GetFloorHeight(o->pos, &floorKind, 0xFF) - JAWS_FLOOR_STEP;
            if (floorKind == 2 || floorKind == 0) {
                if (o->pos[1] + cg->vel[1] < floorY) {
                    o->act[2]++;
                    cg->vel[1] = 0.0f;
                    o->pos[1] = floorY;
                }
            } else {
                if (o->pos[1] + cg->vel[1] < o->waterY - 220.0f) {
                    o->act[2] = 0x14;
                    cg->vel[1] = 0.0f;
                    o->pos[1] = o->waterY - 220.0f;
                }
                if (!(o->pos[1] <= o->waterY) && o->pos[1] + cg->vel[1] <= o->waterY) {
                    play_footstep_sound(o, 2);
                }
            }
        } else {
            floorY = Coll_GetFloorHeight(o->pos, &floorKind, 0xFF) - JAWS_FLOOR_STEP;
            if (o->pos[1] + cg->vel[1] < floorY) {
                o->act[2]++;
                cg->vel[1] = 0.0f;
                o->pos[1] = floorY;
            }
        }
        break;
    case 7:
        o->act[2]++;
        if (o->inWater == 0) {
            spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
        }
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD630[cg->sex * 6 + 4]);
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[0] = 3;
            o->act[1] = 0x10;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    case 10:
        o->act[2]++;
        o->hp = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD630[cg->sex * 6 + 2]);
        o->rot[1] = partner->rot[1] + 0x8000;
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            cg->netStatusFlags |= 0x120;
            Char_DropHeldItems(o, 0);
            cg->grabLock = 0xA0;
            o->act[0] = 4;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            cg->netStatusFlags |= 0x1000;
            serialize_actor_state_message_candidate(o, 1);
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
        }
        if (!(o->motionTracks[0].frame < 124.0f)) {
            o->visible = 0;
        }
        break;
    case 0x14:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -32.0f, &D_006DD630[cg->sex * 6 + 5]);
        break;
    case 0x15:
        if (o->motionTracks[0].event & 0x10) {
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
            o->pushLocal[1] = 60.0f / (gOptions.halfRate ? 16.0f : 32.0f);
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        Coll_GetFloorHeight(o->pos, &floorKind, 3);
        if (floorKind == 3) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    }
}


/* Action 5, Gamma Hunter leaping jaws grab: catches the character mid-leap and swallows or drops them.
   File 1 only. */
void Char_HeldInLeapingJaws(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 floorKind = 0;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    s16 goalYaw;
    Vec3 ofsA;
    Vec3 ofsB;
    f32 floorY;

    cg->moveFlags |= 0x1F;
    cg->hitOffTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0 && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            switch (o->act[2]) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                o->act[2] = 5;
                break;
            }
        }
        if (!Enemy_SavesActionInSet(partner) || cg->grabSignal == 6) {
            switch (o->act[2]) {
            case 0:
            case 1:
            case 2:
            case 3:
                o->act[2] = 0xFF;
                break;
            case 4:
                o->act[2] = 5;
                break;
            }
        }
    }
    if (o->act[2] >= 5) {
        cg->moveFlags &= ~1;
    }
    if (o->act[2] != prevStep) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++;
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o);
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 0x19;
        goalYaw = ((Thing *)grabber)->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &goalYaw, 1.0f, 2.0f);
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD690[cg->sex * 6]);
        goalYaw = partner->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &goalYaw, 1.0f, 2.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        goalYaw = partner->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &goalYaw, 1.0f, 2.0f);
        break;
    case 3:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -8.0f, &D_006DD690[cg->sex * 6 + 1]);
        activate_actor_animation_track_banks(o);
        o->rot[1] = partner->rot[1] + 0x8000;
        ofsA = D_006DD8E8;
        flvecApplyMat33_2(&ofsA.x, ((GrabModelBones *)partner->model)->bones[19]->world);
        o->pos[0] = ofsA.x + ((GrabModelBones *)partner->model)->bones[19]->world[3][0];
        o->pos[1] = ofsA.y + ((GrabModelBones *)partner->model)->bones[19]->world[3][1];
        o->pos[2] = ofsA.z + ((GrabModelBones *)partner->model)->bones[19]->world[3][2];
        o->pos[0] -= ((GrabModelBones *)o->model)->bones[2]->local[3][0];
        o->pos[1] -= ((GrabModelBones *)o->model)->bones[2]->local[3][1];
        o->pos[2] -= ((GrabModelBones *)o->model)->bones[2]->local[3][2];
        Char_TakeHitByKind(o, 0x2C);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x2D);
        }
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2] = 10;
        } else {
            ofsB = D_006DD8F8;
            flvecApplyMat33_2(&ofsB.x, ((GrabModelBones *)partner->model)->bones[19]->world);
            o->pos[0] = ofsB.x + ((GrabModelBones *)partner->model)->bones[19]->world[3][0];
            o->pos[1] = ofsB.y + ((GrabModelBones *)partner->model)->bones[19]->world[3][1];
            o->pos[2] = ofsB.z + ((GrabModelBones *)partner->model)->bones[19]->world[3][2];
            o->pos[0] -= ((GrabModelBones *)o->model)->bones[2]->local[3][0];
            o->pos[1] -= ((GrabModelBones *)o->model)->bones[2]->local[3][1];
            o->pos[2] -= ((GrabModelBones *)o->model)->bones[2]->local[3][2];
        }
        break;
    case 5:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD690[cg->sex * 6 + 3]);
        activate_actor_animation_track_banks(o);
        if (partner != NULL) {
            ((CharPairedGrabView *)partner)->grabSignal = 4;
            o->rot[1] = partner->rot[1] + 0x8000;
        }
        break;
    case 6:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        floorKind = 0;
        if (o->inWater != 0) {
            floorY = Coll_GetFloorHeight(o->pos, &floorKind, 0xFF) - JAWS_FLOOR_STEP;
            if (floorKind == 2 || floorKind == 0) {
                if (o->pos[1] + cg->vel[1] < floorY) {
                    o->act[2]++;
                    cg->vel[1] = 0.0f;
                    o->pos[1] = floorY;
                }
            } else {
                if (o->pos[1] + cg->vel[1] < o->waterY - 220.0f) {
                    o->act[2] = 0x14;
                    cg->vel[1] = 0.0f;
                    o->pos[1] = o->waterY - 220.0f;
                }
                if (!(o->pos[1] <= o->waterY) && o->pos[1] + cg->vel[1] <= o->waterY) {
                    play_footstep_sound(o, 2);
                }
            }
        } else {
            floorY = Coll_GetFloorHeight(o->pos, &floorKind, 0xFF) - JAWS_FLOOR_STEP;
            if (o->pos[1] + cg->vel[1] < floorY) {
                o->act[2]++;
                cg->vel[1] = 0.0f;
                o->pos[1] = floorY;
            }
        }
        break;
    case 7:
        o->act[2]++;
        if (o->inWater == 0) {
            spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
        }
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD690[cg->sex * 6 + 4]);
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[0] = 3;
            o->act[1] = 0x10;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    case 10:
        o->act[2]++;
        o->hp = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD690[cg->sex * 6 + 2]);
        o->rot[1] = partner->rot[1] + 0x8000;
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            cg->netStatusFlags |= 0x120;
            Char_DropHeldItems(o, 0);
            cg->grabLock = 0xA0;
            o->act[0] = 4;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            cg->netStatusFlags |= 0x1000;
            serialize_actor_state_message_candidate(o, 1);
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
        }
        if (!(o->motionTracks[0].frame < 124.0f)) {
            o->visible = 0;
        }
        break;
    case 0x14:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -32.0f, &D_006DD690[cg->sex * 6 + 5]);
        break;
    case 0x15:
        if (o->motionTracks[0].event & 0x10) {
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
            o->pushLocal[1] = 60.0f / (gOptions.halfRate ? 16.0f : 32.0f);
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    case 0xFF:
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        Coll_GetFloorHeight(o->pos, &floorKind, 3);
        if (floorKind == 3) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    }
}

#endif
