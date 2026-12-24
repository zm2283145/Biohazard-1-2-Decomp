/* FILE 1 ONLY | game > player > action_tables_f1.c */
/* The action byte selects a handler, which can dispatch again using the step byte. */
#include "char_action_steps.h"

/* Actions. */
CharStep jtbl_006DECD0[14] = {
    Char_ActAppear,
    Char_RunKindStep,
    Char_StepWeaponAction,
    actor_action_three_secondary_dispatch,
    actor_action_four_secondary_dispatch,
    Actor_RunActionFive,
    actor_action_six_secondary_initialize_and_tick,
    (CharStep)func_0064A660,
    (CharStep)actor_dispatch_noop,
    (CharStep)actor_dispatch_noop,
    (CharStep)actor_dispatch_noop,
    (CharStep)actor_dispatch_noop,
    (CharStep)actor_dispatch_noop,
    (CharStep)actor_dispatch_noop,
};

/* Action 5, paired motions. */
CharStep D_006DD850[22] = {
    Char_StepPairedGrab3,
    Char_HeldByZombie,
    Char_StepPairedGrab2,
    Char_HeldByNeptune,
    Char_StepPairedGrab5,
    Char_StepPairedGrab6,
    Char_StepPairedGrab7,
    Char_StepPairedGrab8,
    Char_HeldByDog,
    Char_StepPairedGrab11,
    Char_StepPairedGrab12,
    Char_HeldByLeechman,
    Char_StepPairedGrab3,
    Char_StepPairedGrab17,
    Char_StepPairedGrab19,
    Char_StepPairedGrab18,
    Char_BittenByPattern,
    Char_StepPairedGrab23,
    Char_StepPairedGrab21,
    Char_HeldInJaws,
    Char_HeldInLeapingJaws,
    Char_StepPairedGrab26,
};
