/* BOTH GAMES | game > enemies > regis licker > regis_licker.c */
/* Regis Licker (type 20). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "item.h"
#include "job.h"
#include "options.h"
#include "vu0.h"

s32 Thing_PickTarget(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 bank, s32 a);
extern f32 D_006F4DC8[][3];
extern void (*jtbl_006D64A8[])(Thing *t);
extern void (*jtbl_006D64C0[])(Thing *t);
extern void (*jtbl_006D64D0[])(Thing *t);

void select_related_actor_motion_or_tick_when_already_selected_candidate(Thing *t, s32 motion, f32 start);
void finish_related_actor_reaction_by_health_candidate(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);

s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, void *p, u32 range, s32 a, f32 far);
void set_related_actor_action_and_initialize_transition_candidate(Thing *t, s32 act, s32 step);

void choose_related_actor_pitch_blend_from_node_direction_candidate(Thing *t);
u8 tick_related_actor_blended_motion_and_consume_root_delta_candidate_00580E50(Thing *t, f32 speed);
extern void (*jtbl_23A850)(Thing *t);

/* Runs the handler for the actor's sub-action from the idle table jtbl_006D64A8. */
void dispatch_related_actor_idle_turn_and_timed_wait_with_embedded_idle_policy_candidate(Thing *t) {
    jtbl_006D64A8[t->act[1]](t);
}

/* Idles in motion 0 until the wait ends, then moves the actor to action 1, sub-action 1 when a target within 400 units
   is admitted. */
void func_0057F400(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (t->unkE > 0) {
            t->unkE--;
        } else if (Thing_PickTarget(t, 0xFA)) {
            if (test_and_apply_related_actor_interaction_admission_candidate(t, t->target, 0x10000, 0xE, 400.0f)) {
                set_related_actor_action_and_initialize_transition_candidate(t, 1, 1);
            }
        }
        break;
    }
}

/* Starts motion 0 on the related actor, counts down its wait, then returns it to action 1. */
void suppress_contact_queue(Thing *t) {
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            set_related_actor_action_and_initialize_transition_candidate(t, 1, 0);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Runs the handler for the actor's sub-action from the attack table jtbl_006D64C0. */
void dispatch_related_actor_attack_and_apply_pitch_blended_joint_scale_candidate(Thing *t) {
    jtbl_006D64C0[t->act[1]](t);
}

/* Plays an attack aimed up or down by the pitch blend, stretching the matrix of one model part by the scale at 0xC40,
   then goes back to action 1. */
void func_0057F680(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        choose_related_actor_pitch_blend_from_node_direction_candidate(t);
        t->parts[33] &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x3E, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1][0]) > 0) {
            set_related_actor_action_and_initialize_transition_candidate(t, 1, 0);
        }
        if (FIELD(t, f32, VER(0xC40, 0xC5C)) != 1.0f) {
            flmatScaleFactor33((Mat44 *)(*(u8 **)((u8 *)t->model + 0x890) + 0x40), 1.0f, 1.0f,
                               FIELD(t, f32, VER(0xC40, 0xC5C)));
        }
        break;
    case 2:
        if (tick_related_actor_blended_motion_and_consume_root_delta_candidate_00580E50(t, D_006F4DC8[t->unkBA1][0]) > 0) {
            set_related_actor_action_and_initialize_transition_candidate(t, 1, 0);
        }
        if (FIELD(t, f32, VER(0xC40, 0xC5C)) != 1.0f) {
            flmatScaleFactor33((Mat44 *)(*(u8 **)((u8 *)t->model + 0x890) + 0x40), 1.0f, 1.0f,
                               FIELD(t, f32, VER(0xC40, 0xC5C)));
        }
        break;
    }
}

/* Sets bit 0x10 of the actor's set record and runs the handler for its sub-action from jtbl_006D64D0. */
void related_actor_variant_motion_dispatch_with_class_flag_candidate(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    jtbl_006D64D0[t->act[1]](t);
}

/* Plays a reaction motion (0xB + act[3]), then picks the next action by health. */
void func_00580100(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, t->act[3] + 0xB, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            finish_related_actor_reaction_by_health_candidate(t);
        }
        break;
    }
}

/* Sets the actor's 0x301 flags and runs the handler for its sub-action from jtbl_23A850. */
void func_00580290(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    (&jtbl_23A850)[t->act[1]](t);
}
