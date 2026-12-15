/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter.c */
/* Alpha hunter, MA-124 (type 22). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"

extern void (*jtbl_006DAEB0[])(Thing *t);
extern void (*jtbl_006DAEE0[])(Thing *t);
extern void (*jtbl_006DAE90[])(Thing *t);
extern void (*jtbl_006DAF30[])(Thing *t);

void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(Thing *t, s32 motion);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(Thing *t);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

void save_actor_60f710_state_transition_and_select_event_code_candidate(Thing *t, s32 act, s32 step);
void activate_actor_animation_track_banks(Thing *t);
extern u8 D_00386310[];
extern u8 D_0071A04C[];
extern u8 D_0071A04E[];

u8 Thing_TurnBy(Thing *t, s16 diff, s16 step);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(Thing *t, s32 motion);

#ifdef VERSION_F2
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(Thing *t, s32 motion);
#endif
extern void (*jtbl_23AB48)(Thing *t);

void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
void turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(Thing *t, f32 *to, s32 limit);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
s16 func_00603420(s32 a);

s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(Thing *t);
extern void (*jtbl_006DAF00[])(Thing *t);

/* Idles until its wait ends; when a target comes into range it waits a random reaction time and then goes for it if it
   is still there. */
void tick_actor_60f710_idle_animation_and_delayed_target_reaction_candidate(Thing *t) {
    s16 n;

    switch (t->act[3]) {
    case 0:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->unkE < 0) {
                choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(t);
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            t->act[3]++;
#ifdef VERSION_F2
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
#else
            t->unkE = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
#endif
        }
        break;
    case 1:
#ifdef VERSION_F2
        n = FIELD(t, s16, 0xC) - 1;
        FIELD(t, s16, 0xC) = n;
#else
        n = t->unkE - 1;
        t->unkE = n;
#endif
        if (n < 0) {
            if (Thing_PickTarget(t, 0xFA)) {
                set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(t);
            } else {
                t->act[3] = 0;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/alpha_hunter/alpha_hunter_2_f2.c. */
/* Walks backward five units a frame while turning to face the target. */
void tick_actor_60f710_secondary_eight_backstep_toward_required_target_candidate(Thing *t) {
    Thing *tgt = t->target;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603420(0x16); /* match: the original passes a stray 0x16 in a0 */
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 1);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->unkC82 = 1;
        t->pos[0] -= 5.0f * func_003400C0(t->rot[1]);
        t->pos[2] -= 5.0f * func_00340100(t->rot[1]);
        turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(t, tgt->pos, 0x600);
        tick_actor_animation_tracks_candidate(t, 1.0f);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, (u8 *)t + 0xC38);
        break;
    }
}

/* Stands for 30 frames, turns half round with motion 0x1C and starts over. */
void tick_actor_60f710_secondary_twelve_repeated_half_turn_animation_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 0x1E;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            t->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x1C);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 1;
            t->unkE = 0x1E;
            t->rot[1] += -0x8000;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(t, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    }
}

/* Action 2 of a 0x60F710 actor: runs the handler for its sub-action. */
void dispatch_actor_60f710_primary_two_and_tick_merged_motion12_action_candidate(Thing *t) {
    jtbl_006DAE90[t->act[1]](t);
}

/* Turns toward the target: a large turn plays motion 0x1C first, then the actor turns at most 0x800 a frame, plays
   motion 0x12 and moves to action 1, sub-action 2. */
void func_005DFD40(Thing *t) {
    switch (t->act[2]) {
    case 0:
        FIELD(t, s16, 0x10) = t->unkBD8 + t->rot[1];
        if (t->unkBD8 >= 0x5000 || t->unkBD8 < -0x4FFF) {
            t->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x1C);
        } else {
            t->act[2] += 2;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0);
        }
        t->parts[33] &= 0xFE;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] += -0x8000;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(t, 0);
        }
        break;
    case 2:
        if (Thing_TurnBy(t, FIELD(t, s16, 0x10) - t->rot[1], 0x800)) {
            t->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x12);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 1, 2);
        }
        break;
    }
}

/* Action 3 of a 0x60F710 actor: sets bit 0x10 of its set record and runs the handler for its sub-action. */
void dispatch_actor_60f710_primary_three_and_tick_merged_recoil_variant_candidate(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    jtbl_006DAEB0[t->act[1]](t);
}

/* Plays motion 9, or one of motions 6 to 8 at random, then goes for a target in range or goes back to idling or
   roaming. */
void func_005E07C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(
            t, FIELD(t, u8, 0xB1F) != 0 ? 9 : random_number(1) % 3 + 6);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (Thing_PickTarget(t, 0xFA)) {
                choose_actor_60f710_next_target_action_or_secondary_three_candidate(t);
            } else {
                choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(t);
            }
        }
        break;
    }
}

/* Plays reaction motion 0xC or 0xD, then moves the actor to action 4 with a sub-action picked by its health and
   alignment mode (0xBA3). */
void tick_actor_60f710_primary_three_secondary_four_exact_completion_recovery_candidate(Thing *t) {
    t->unkC94 |= VER(1, 0x201);
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
#ifdef VERSION_F2
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(t, FIELD(t, u8, 0xB37) ? 0xD : 0xC);
#else
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, FIELD(t, u8, 0xB1F) ? 0xD : 0xC);
#endif
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp <= 0) {
                if (t->unkBA3 == 1) {
                    save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 2);
                } else {
                    save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 0);
                }
            } else {
                if (t->unkBA3 == 1) {
                    save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 3);
                } else {
                    save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 1);
                }
            }
        }
        break;
    }
}

/* Plays reaction motion 0x1E or 0x1D, then moves the actor to action 4 with a sub-action picked by its set record and
   alignment mode (0xBA3). */
void tick_actor_60f710_primary_three_secondary_six_motion1e_or1d_terminal_variant_candidate(Thing *t) {
    t->unkC94 |= 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (FIELD(t, u8, 0xB1F) == 0) {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x1E);
        } else {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x1D);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (D_0071A074[t->set * 0x60] == 1) {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 4);
            } else if (t->unkBA3 == 1) {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 2);
            } else {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 0);
            }
        }
        break;
    }
}

/* Action 4 of a 0x60F710 actor: runs the handler for its sub-action. */
void dispatch_actor_60f710_primary_four_and_tick_merged_direction_two_restore_candidate(Thing *t) {
    jtbl_006DAEE0[t->act[1]](t);
}

/* Holds the first frame of motion 0xF until the actor's D_00386310 entry is 0xFF, then restores its health from its
   set record and moves it to action 4, sub-action 1. */
void func_005E1470(Thing *t) {
    t->unkC94 |= 1;
    t->unk54A = 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 2;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0xF);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (D_00386310[t->set] == 0xFF) {
            D_0071A075[t->set * 0x60] = 0;
            t->hp = *(s16 *)&D_0071A04E[t->set * 0x60];
            *(s16 *)&D_0071A04C[t->set * 0x60] = *(s16 *)&D_0071A04E[t->set * 0x60];
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 1);
        }
        break;
    }
}

/* Holds the first frame of motion 0xE until the actor's D_00386310 entry is 0xFF, then restores its health from its
   set record and moves it to action 4, sub-action 3. */
void tick_actor_60f710_primary_four_direction_one_restore_candidate(Thing *t) {
    t->unkC94 |= 1;
    t->unk54A = 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0xE);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (D_00386310[t->set] == 0xFF) {
            D_0071A075[t->set * 0x60] = 0;
            t->hp = *(s16 *)&D_0071A04E[t->set * 0x60];
            *(s16 *)&D_0071A04C[t->set * 0x60] = *(s16 *)&D_0071A04E[t->set * 0x60];
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 3);
        }
        break;
    }
}

/* Runs the enemy's step from jtbl_006DAF00. */
void dispatch_actor_60f710_primary_five_and_hide_merged_inactive_states_candidate(Thing *t) {
    jtbl_006DAF00[t->act[1]](t);
}

/* The same as Moth_Hide. */
void func_005E1AC0(Thing *t) {
    t->visible = 0;
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
}

/* Action 7 of a 0x60F710 actor: runs the handler for its sub-action. */
void dispatch_actor_60f710_primary_seven_and_tick_merged_interaction_proxy_candidate(Thing *t) {
    jtbl_006DAF30[t->act[1]](t);
}

/* Runs the handler for the actor's sub-action from jtbl_23AB48. */
void func_005E3090(Thing *t) {
    (&jtbl_23AB48)[t->act[1]](t);
}
