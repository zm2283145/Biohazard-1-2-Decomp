/* FILE 1 ONLY | game > player > action_tables_f1.c */
/* The action byte selects a handler, which can dispatch again using the step byte. */
#include "char_action_steps.h"

/* Actions. */
CharStep jtbl_006DECD0[14] = {
    Char_ActAppear,
    Char_RunKindStep,
    actor_action_two_secondary_resource_animation_candidate,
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
    update_actor_paired_contact_response_phases_and_partner_signals_candidate,
    update_paired_actor_response_with_orientation_banks_terminal_loops_and_partner_offsets_candidate,
    update_paired_response_wait62_active63_and_release4_sequence_candidate,
    update_paired_timed_turn_wait62_response_with_three_release_branches_candidate,
    func_00612710,
    func_006180F0,
    func_00612210,
    func_00611B80,
    update_paired_directional_health_escape_and_terminal_motion_variants_candidate,
    update_paired_same_yaw_two62_stages_then63_release_candidate,
    update_paired_opposite_yaw_one62_stage_then63_terminal_candidate,
    func_006110B0,
    update_actor_paired_contact_response_phases_and_partner_signals_candidate,
    func_00612EF0,
    func_00613480,
    update_paired_opposite_yaw_joint_alignment_then_recoil_and_directional_release_candidate,
    func_006178C0,
    update_paired_directional_offset_interpolation_yaw_and_health_events_candidate,
    update_paired_same_yaw_two_descriptor_ground3_release_candidate,
    func_00615CC0,
    func_006168B0,
    func_00617440,
};
