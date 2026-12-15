/* BOTH GAMES | game > enemies > dog > dog_3.c */
/* Cerberus, the zombie dog (type 2): starting its motions and actions. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

extern u8 D_0023BF7C; /* frames per game frame */
extern EnemySet D_0071A030[];

void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(Thing *t, s32 act, s32 step);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(Thing *t);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);

/* NOT USED BY FILE 2: its own is in game/enemies/dog/dog_7_f2.c. */
/* Starts a motion, blending into it over 10 frames in action 1 (except from 0xE, 0xF and 0x1F) and from 0x1F into 0x24
   in action 3. A motion that is playing already plays on. */
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 1 && cur != 0x1F && cur != 0xF && cur != 0xE) {
            blend = 10.0f;
        } else if (t->act[0] == 3 && motion == 0x24 && cur == 0x1F) {
            blend = 10.0f;
        } else if (cur == 0x14 && motion == 0x15) {
            blend = 0.0f;
        }
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Goes to action 4: step 5 when it is dead and its set says so (byte 0x44 is 1), else step 1. */
void select_health_and_runtime_slot_flag_terminal_transition_candidate(Thing *t) {
    if (t->hp <= 0 && D_0071A030[t->set].unk43[1] == 1) {
        save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 4, 5);
    } else {
        save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 4, 1);
    }
}

/* Starts an action at a step. */
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(t);
    t->unkC36 = 1;
}

/* Puts its upper body straight: clears the byte at 0xD01 and the four halfwords at 0xD04 (File 2: 0x18 higher). */
void clear_actor_upper_body_turn_interpolation_offsets_candidate(Thing *t) {
    FIELD(t, s16, VER(0xD08, 0xD20)) = FIELD(t, s16, VER(0xD0A, 0xD22)) = FIELD(t, s16, VER(0xD04, 0xD1C)) =
        FIELD(t, s16, VER(0xD06, 0xD1E)) = FIELD(t, u8, VER(0xD01, 0xD19)) = 0;
}

/* Starts to turn round to its target, with the motion for that side from frame 12, and keeps the angle in unk9A. */
void copy_cached_bearing_step_and_select_twelve_unit_motion_transition_candidate(Thing *t) {
    t->unk9A = t->unkBD8;
    if (t->unkBD8 < 0) {
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, VER(0xF, 0xD), 12.0f);
    } else {
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, VER(0xE, 0xC), 12.0f);
    }
}

/* Starts to turn toward the side its target is on, by 0x139 a game frame (unk9A). */
void func_005DA220(Thing *t) {
    if (t->unkBD8 < 0) {
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, VER(0xA, 9), 0.0f);
        t->unk9A = D_0023BF7C * -0x139;
    } else {
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, VER(9, 8), 0.0f);
        t->unk9A = D_0023BF7C * 0x139;
    }
    activate_actor_animation_track_banks(t);
}

/* NOT USED BY FILE 2: its own is in game/enemies/dog/dog_8_f2.c. */
/* Starts the motion of a dog that has just been set up: lying down (motion 0x2B from frame 102) in action 4, else
   motion act[3]. */
void initialize_actor_primary_four_motion_or_current_action_variant_candidate(Thing *t) {
    if (t->act[0] == 4) {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x2B, 102.0f, 0.0f);
    } else {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, (s16)(s32)t->act[3], 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}
