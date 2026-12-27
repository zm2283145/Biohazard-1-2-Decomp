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
