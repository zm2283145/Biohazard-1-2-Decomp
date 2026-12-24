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
    update_paired_actor_response_with_orientation_banks_terminal_loops_and_partner_offsets_candidate,
    update_paired_response_wait62_active63_and_release4_sequence_candidate,
    update_paired_timed_turn_wait62_response_with_three_release_branches_candidate,
    Char_StepPairedGrab5,
    Char_StepPairedGrab6,
    Char_StepPairedGrab7,
    Char_StepPairedGrab8,
    update_paired_directional_health_escape_and_terminal_motion_variants_candidate,
    Char_StepPairedGrab11,
    Char_StepPairedGrab12,
    func_006110B0,
    Char_StepPairedGrab3,
    Char_StepPairedGrab17,
    Char_StepPairedGrab19,
    Char_StepPairedGrab18,
    func_006178C0,
    Char_StepPairedGrab23,
    Char_StepPairedGrab21,
    func_00615CC0,
    func_006168B0,
    Char_StepPairedGrab26,
};
