/* BOTH GAMES | game > enemies > gamma hunter > gamma_hunter.c */
/* Gamma hunter (type 23). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"

extern void (*D_006D6250[])(Thing *t);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(Thing *t, s32 motion, f32 start);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);
void set_actor_family_primary_substate_and_reinitialize_phase_timer(Thing *t, s32 a, s32 b);
void choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(Thing *t);
void func_0057E760(Thing *t, s32 a);
extern u8 D_00386310[];

extern void (*jtbl_006D62A0[])(Thing *t);
extern void (*jtbl_006D62B0[])(Thing *t);

void func_006050D0(Thing *t);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
extern void (*jtbl_006D6280[])(Thing *t);

s16 Thing_GetPlayerBackAngle(Thing *t, s32 a);
extern u8 D_0023BF7C;
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 p);
void randomize_actor_family_secondary_variant_for_selected_states_candidate(Thing *t);

/* An enemy's action 1: its contact update, then its step from D_006D6250. */
void dispatch_nine_primary_one_states_after_contact_motion_update_candidate(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x11);
    D_006D6250[t->act[1]](t);
}

/* Starts one of two idle motions, then chooses the actor's next state from its contact and target when the
   animation ends. */
void primary_one_state3_select_idle(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (FIELD(t, u8, 0x188) != 0) {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 3, 0.0f);
        } else {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        }
        break;
    }
}

/* Runs the handler for the actor's sub-action from jtbl_006D6280. */
void func_0057B020(Thing *t) {
    jtbl_006D6280[t->act[1]](t);
}

/* While the actor has a target, turns it to the target's back and plays motion 0xF with its contact descriptor,
   stretched (at most 2.5) to the height of one of the target's model parts; then moves to action 1, sub-action 3. */
void func_0057B040(Thing *t) {
    Thing *p = t->target;
    f32 d;

    if (p != NULL) {
        t->unkBA5 = 1;
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            t->parts[33] &= 0xFE;
            t->rot[1] = Thing_GetPlayerBackAngle(t, (s8)p->kind);
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0xF, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, VER(0x4D, 0x4E), 1);
            d = (*(f32 *)(*(u8 **)((u8 *)p->model + 0x844) + 0x34) - t->pos[1]) / 200.0f;
            /* match: the first store at 0xC40 (0xC5C in File 2) as an integer address keeps the second from sharing its
               base. */
            *(f32 *)((s32)t + VER(0xC40, 0xC5C)) = d;
            if (d > 2.5f) {
                FIELD(t, f32, VER(0xC40, 0xC5C)) = 2.5f;
            }
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 1, 3);
            }
            break;
        }
    }
}

/* Plays motion 0x10 with sound 0x6A of table 1, then returns the actor to action 1 step 3. */
void primary_two_state7_descriptor10_contact(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 0x115) &= 0xFE;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x10, 0.0f);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x6A, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 1, 3);
        }
        break;
    }
}

/* Action 3: sets bit 0x10 of the actor's set record and runs the handler for its sub-action. */
void dispatch_primary_three_and_state0_paired_response_descriptor_candidate(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    jtbl_006D62A0[t->act[1]](t);
}

/* Plays one of two reaction motions (by the low bit of act[3]), from 0x1F when byte 0x188 is set and from 0x1D
   otherwise, then picks the next state. */
void func_0057C040(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (FIELD(t, u8, 0x188) != 0) {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, (t->act[3] & 1) + 0x1F, 0.0f);
        } else {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, (t->act[3] & 1) + 0x1D, 0.0f);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        }
        break;
    }
}

/* Plays one of four reactions to a hit, by the byte at 0x188 and the side the hit came from, then picks the next
   state. */
void tick_four_way_response(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (FIELD(t, u8, 0x188) != 0) {
            if (FIELD(t, u8, VER(0xB1F, 0xB37)) == 0) {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x23, 0.0f);
            } else {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x24, 0.0f);
            }
        } else {
            if (FIELD(t, u8, VER(0xB1F, 0xB37)) == 0) {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x21, 0.0f);
            } else {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x22, 0.0f);
            }
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        }
        break;
    }
}

/* Action 4: runs the handler for the actor's sub-action. */
void dispatch_primary_four_and_state0_descriptor2c_countdown_candidate(Thing *t) {
    jtbl_006D62B0[t->act[1]](t);
}

/* Keeps the actor down in motion 0x2C until its wait ends or, when it started with none, until its D_00386310 entry is
   0xFF, then moves it to action 4, sub-action 1. */
void func_0057C840(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unk520 == 0x25 || t->unk520 == 0x2A) {
            t->rot[1] += -0x8000;
        }
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x2C, 0.0f);
        activate_actor_animation_track_banks(t);
        func_006050D0(t);
        if (t->unkE < 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (D_00386310[t->set] == 0xFF) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x2C, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
    func_0057E760(t, 0);
}

/* Starts motion 0x30 for an actor whose health is gone, then moves it to action 4, substate 3 when the animation
   ends. */
void primary_four_state5_zero_health(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x30, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 3);
        }
        break;
    }
    func_0057E760(t, 0);
}

/* Starts motion 0x33 for an actor whose health is gone, then moves it to action 4, substate 6 when the animation
   ends. */
void primary_four_state8_zero_health(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x33, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 6);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/gamma_hunter/gamma_hunter_f2.c. */
/* Picks one of two motion variants (act[3]) at random in action 1 steps 0, 2, 6 and 7 and action 3 step 0. */
void randomize_actor_family_secondary_variant_for_selected_states_candidate(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 0:
            t->act[3] = random_number(1) & 1;
            break;
        case 6:
        case 7:
            t->act[3] = random_number(1) & 1;
            break;
        case 2:
            t->act[3] = random_number(1) & 1;
            break;
        }
    } else if (t->act[0] == 3) {
        if (t->act[1] == 0) {
            t->act[3] = random_number(1) & 1;
        }
    }
}

/* Sets the timers an enemy starts its action and step with: action 1 by step, action 4 steps 0, 3 and 6 by the
   difficulty (-1 when dead); then picks the motion variant. */
/* match: a one-sided case list in the original's compare order (2 and 5 last); the unkE store of the countdown
   families matches without tricks. */
void func_0057D780(Thing *t) {
    t->unkE = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = (random_number(1) & 1) + 1;
            break;
        case 1:
            t->unkE = (random_number(1) % 0x12C + 0x12C) / D_0023BF7C;
            break;
        case 4:
            t->unkE = (random_number(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        case 2:
        case 5:
            t->unkE = (random_number(1) % 0x78 + 0x3C) / D_0023BF7C;
            break;
        }
        break;
    case 4:
        if (t->act[1] == 0 || t->act[1] == 3 || t->act[1] == 6) {
            if (t->hp > 0) {
                t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(
                    t, t->unkC2A);
            } else {
                t->unkE = -1;
            }
        }
        break;
    }
    randomize_actor_family_secondary_variant_for_selected_states_candidate(t);
}
