/* BOTH GAMES | game > enemies > dog > dog.c */
/* Cerberus, the zombie dog (type 2): steps of its actions and the functions that start them.
 *
 *   action 1  moving     its steps are in D_006DA8C0 (File 2: D_0071C590)
 *   action 2  attacking
 *   action 3  hurt
 *   action 4  down or dead
 *   action 5  hidden or resting until its enemy set may start
 *
 * File 2 has its own version of most of them, so only a few of these functions are in both games. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "effect.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "talkcond.h"
#include "zone.h"
#include "task.h"

extern void (*D_006DA8C0[])(Thing *t); /* the steps of action 1 */
extern Vec3 D_006F4DC4[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start);
void select_health_or_counter_reaction_transition_candidate(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 a);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
void activate_actor_animation_track_banks(Thing *t);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(Thing *t, s32 act, s32 step);
void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(Thing *t);
void select_health_and_runtime_slot_flag_terminal_transition_candidate(Thing *t);
s16 Thing_GetPlayerBackAngle(Thing *t, s32 a);
void select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(Thing *t, s32 a);
void clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(Thing *t);
extern u8 D_0023BF7C;
extern EnemySet D_0071A030[];
extern u8 D_00386310[]; /* per enemy set: a timer (0xFF: off) */
s32 Thing_TakeCandidateTarget(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 p);
void seed_actor_action_variant_from_rng_or_cached_bearing_sign_candidate(Thing *t);

/* Action 1. Looks at the players and the enemies, picks a target in steps 4 to 12, shows the dog on the first frame of
   a step and runs the step. */
void dispatch_actor_6055e0_primary_one_cached(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x11);
    if (t->act[1] >= 4 && t->act[1] < 13) {
        Thing_PickTarget(t, 250);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_006DA8C0[t->act[1]](t);
    if (t->act[1] >= 0 && t->act[1] < 4) {
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->unkC37);
    }
}

/* Action 1, step 2. Plays motion 0x12, then goes on to the step in act[3]. */
void tick_actor_6055e0_secondary_two_motion18(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x12, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 1, t->act[3]);
        }
        break;
    }
}

/* Action 1, step 3 (File 2: step 2). Plays motion 4, then picks the next action. */
void tick_actor_6055e0_secondary_three(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 4, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
        }
        break;
    }
}

/* Action 1, step 6 (File 2: step 5). Plays motion 0xD (File 2: 0xB), then goes on to the step in act[3]. */
void tick_actor_6055e0_secondary_six_motion_d(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, VER(0xD, 0xB), 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_006F4DC4[t->unkBA1].x) > 0) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 1, t->act[3]);
        }
        break;
    }
}

/* Action 1, step 8. With a target, plays motion 0xB, then picks the next action. */
void tick_actor_6055e0_secondary_eight_motion(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0xB, 0.0f);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            }
            break;
        }
    }
}

/* Action 1, step 10. Watches its target with motion 2. Picks the next action when the motion has ended as often as unkE
   says, or when it ends with the target more than a quarter turn to the side. */
void tick_actor_6055e0_secondary_ten_motion2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 2, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            s16 n = t->unkE - 1;

            t->unkE = n;
            if (n <= 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else if (t->unkBD8 > 0x4000 || t->unkBD8 < -0x4000) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            }
        }
        break;
    }
    select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 1);
}

/* Action 1, step 11. The same with motion 3, which loops. */
void tick_actor_6055e0_secondary_eleven(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 3, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            s16 n = t->unkE - 1;

            t->unkE = n;
            if (n <= 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else if (t->unkBD8 > 0x4000 || t->unkBD8 < -0x4000) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            }
        }
        break;
    }
    select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 1);
}

/* Action 1, step 13. Does nothing. */
void func_005D5A00(void) {
}

/* Action 1, step 14. Does nothing. */
void func_005D5A10(void) {
}

/* Action 2, step 1. Lunges at its target (motion 0x16). When it gets hold of a player or NPC it goes to step 2,
   otherwise it plays motion 0x17 and picks the next action. */
void tick_contact_sequence(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x16, 0.0f);
            FIELD(t, u8, 0x115) &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x12, 1);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                t->act[2]++;
                FIELD(t, u8, 0x115) |= 1;
            } else if (t->unkB1E == 1) {
                if (Thing_TakeCandidateTarget(t)) {
                    save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 2, 2);
                }
            }
            break;
        case 2:
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x17, 0.0f);
            break;
        case 3:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            }
            break;
        }
    }
}

/* Action 3, step 1. Is thrown back by a hit (motion 0x1F), turned away from the attacker. Then falls (step 5) when it
   is tilted, else goes to action 4. */
void tick_actor_primary_three_secondary_one(Thing *t) {
    Thing *attacker = t->attacker;

    if (attacker != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x1F, 0.0f);
            t->rot[1] = Thing_GetPlayerBackAngle(t, (s8)attacker->kind);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                if (t->rot[0] != 0) {
                    save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 3, 5);
                } else {
                    select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
                }
            }
            break;
        }
    }
}

/* Action 3, step 2. Plays motion 0x20, then gets over the hit or goes down. */
void tick_actor_primary_three_secondary_two(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x20, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_health_or_counter_reaction_transition_candidate(t);
        }
        break;
    }
}

/* Action 3, step 3. Plays motion 0x21, then falls (step 5) when it is tilted, else goes to action 4. */
void tick_actor_primary_three_secondary_three(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x21, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->rot[0] != 0) {
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 3, 5);
            } else {
                select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
            }
        }
        break;
    }
}

/* Action 4, step 2. Gets up (motion 0x28), with its full health back when it had none left. Then goes to action 1: step
   12, a turn, when the target is well to the side, else step 10. */
void tick_get_up(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x28, 0.0f);
        D_00386310[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->unkBD8 > 0x1555 || t->unkBD8 < -0x1555) {
                t->unk12 = 0;
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 1, 0xC);
                t->act[3] = 0xA;
            } else {
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 1, 0xA);
            }
        }
        break;
    }
}

/* Action 4, step 3. Goes down with motion 0x29, then lies there (step 1), or is dead (step 5). */
void tick_actor_primary_four_secondary_three(Thing *t) {
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x29, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
        }
        break;
    }
}

/* Action 4, step 4. The same with motion 0x2A. */
void tick_actor_primary_four_secondary_four(Thing *t) {
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x2A, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
        }
        break;
    }
}

/* Action 4, step 5. Dead: fades out over a second, then goes to action 5, step 5, and tells the other players. */
void tick_fade_out_dormant(Thing *t) {
    s16 frames;
    u8 level;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        frames = 60 / D_0023BF7C;
        *(s16 *)t->unkC = frames;
        t->unkE = frames;
        t->hp = 0;
        break;
    case 1:
        if (--t->unkE <= 0) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 5, 5);
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 6;
            D_0071A030[t->set].unk2A = 6;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        } else {
            level = t->unkE * 255 / *(s16 *)t->unkC;
            t->color[3] = t->color[0] = t->color[1] = t->color[2] = level;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 0.0f);
}

/* Starts action 1: idling (step 0) 7 times in 10, else step 1. Coming from step 1 to step 0 it starts at act[2] 5. */
void choose_actor_6055e0_primary_one_idle_or_roam_by_rng_candidate(Thing *t) {
    u16 r;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    r = random_number(1);
    if ((u32)(r % 10) < 7) {
        t->unkBA0 = 0;
        if (t->act[1] == 1) {
            t->act[2] = 5;
        }
    } else {
        t->unkBA0 = 1;
    }
    t->act[1] = t->unkBA0;
    clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(t);
    t->unkC36 = 1;
}

/* Starts action 1 at step 3. From motion 0x11 it starts step 2 first, which goes on to step 3. */
void choose_actor_6055e0_close_target_transition_by_current_motion_candidate(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[1] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk520 == 0x11) {
        t->act[1] = 2;
        t->act[3] = 3;
    }
    clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(t);
    t->unkC36 = 1;
}

/* Picks what follows a hit. Without health, or with unkC2E at 1000, the dog goes down: from step 2 by action 3 step 3,
   from step 0 by action 4 step 3. Otherwise it goes to action 1, step 5. */
void select_health_or_counter_reaction_transition_candidate(Thing *t) {
    if (t->hp <= 0 || t->unkC2E >= 1000) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        if (t->act[1] == 2) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 3, 3);
        } else if (t->act[1] == 0) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 4, 3);
        }
    } else {
        save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 1, 5);
    }
}

/* Picks the variant of the step (act[3]): at random in action 1 step 0 (of 2) and action 3 step 0 (of 3), by the side
   the target is on in action 1 steps 9 and 13. */
void seed_actor_action_variant_from_rng_or_cached_bearing_sign_candidate(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 0:
            t->act[3] = random_number(1) & 1;
            break;
        case 9:
            if (t->unkBD8 < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 0xD:
            if (t->unkBD8 < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        }
    } else if (t->act[0] == 3) {
        if (t->act[1] == 0) {
            t->act[3] = random_number(1) % 3;
        }
    }
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Sets the timers a step starts with, then picks its variant. Lying down (action 4, step 1) takes longer or shorter by
   the difficulty, and has no end (-1) for a dead dog. */
void clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(Thing *t) {
    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 1:
        case 7:
        case 9:
            t->unkE = (random_number(1) % 180 + 120) / D_0023BF7C;
            break;
        case 12:
            t->unkE = (random_number(1) % 180 + 120) / D_0023BF7C;
            *(s16 *)t->unkC = t->unk12;
            break;
        case 4:
        case 5:
            t->unkE = (random_number(1) % 480 + 120) / D_0023BF7C;
            break;
        case 0:
        case 10:
        case 11:
            t->unkE = random_number(1) % 3 + 1;
            break;
        }
        break;
    case 4:
        if (t->act[1] == 1) {
            if (t->hp > 0) {
                t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(
                    t, t->unkC2A);
            } else {
                t->unkE = -1;
            }
        }
        break;
    }
    seed_actor_action_variant_from_rng_or_cached_bearing_sign_candidate(t);
}

/* Starts a jump: keeps its speed and gravity and sets unkE to how many frames it takes to come down height below. */
void set_ballistic_timer_scaled(Thing *t, f32 height, f32 speed) {
    f32 accel = (f32)(u32)D_0023BF7C;

    t->pushB.unk6 = speed;
    t->unkD0 = accel;
    t->unkE = D_0023BF7C * (s16)(s32)((speed + func_00341860(speed * speed + 2.0f * accel * height)) / accel);
    if (t->unkE == 0) {
        t->unkE = 1;
    }
}
