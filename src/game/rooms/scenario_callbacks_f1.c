/* FILE 1 ONLY | game > rooms > scenario_callbacks_f1.c */
/* The sound tasks available to each scenario, in room script order. */
#include "scenario_callbacks.h"

/* Outbreak */
ScenarioTask D_006DA3A0[3] = {
    (ScenarioTask)repeat_npc_sound,
    (ScenarioTask)emit_random_sound_below_height,
    (ScenarioTask)tick_position_sounds,
};

/* Hellfire */
ScenarioTask D_006D4F20[2] = {
    (ScenarioTask)update_periodic_sound_effect,
    (ScenarioTask)update_z_crossing_sound_effect,
};

/* The Hive */
ScenarioTask D_006FD7C0[2] = {
    (ScenarioTask)hive_play_height_sound,
    (ScenarioTask)hive_play_ambient_sound,
};

/* Below Freezing Point */
ScenarioTask D_006FD720[8] = {
    (ScenarioTask)below_freezing_play_yaw_limit_sound,
    (ScenarioTask)below_freezing_play_ambient_sound,
    (ScenarioTask)below_freezing_play_kind16_sound,
    (ScenarioTask)below_freezing_play_low_param_sound,
    (ScenarioTask)below_freezing_play_flag_sounds,
    below_freezing_play_fixed_sound,
    (ScenarioTask)below_freezing_reserve_side_sound,
    below_freezing_wait_for_event_sound,
};

/* Decisions, Decisions */
ScenarioTask D_00707F30[2] = {
    (ScenarioTask)Eff_PlaySoundCrossHeight,
    (ScenarioTask)Task_PlaySoundAtFollowedPart,
};
